#include "GameWindow.h"

#include <SFML/Graphics.hpp>
#include <SFML/Window/Mouse.hpp>
#include <fstream>
#include <iostream>

using namespace sf;

namespace {
    constexpr int CELL_SIZE{ 32 };
    const Font font{ "assets/fonts/Monaco.ttf" };
    const std::array<std::string, 13> cellFiles{
        "assets/textures/celldown.png",   // 0  — открытая пустая
        "assets/textures/cell1.png",      // 1
        "assets/textures/cell2.png",      // 2
        "assets/textures/cell3.png",      // 3
        "assets/textures/cell4.png",      // 4
        "assets/textures/cell5.png",      // 5
        "assets/textures/cell6.png",      // 6
        "assets/textures/cell7.png",      // 7
        "assets/textures/cell8.png",      // 8
        "assets/textures/cellmine.png",   // 9  — мина
        "assets/textures/cellup.png",     // 10 — закрытая
        "assets/textures/cellflag.png",   // 11 — флаг
        "assets/textures/falsemine.png",  // 12 — взорванная мина
        };
}

GameWindow::GameWindow(RenderWindow* window)
    : field_{ loadDifficulty() }
    , window_{ window }
    , rWindow_{ window }
    , rButton_{ window }
    , time_{ font, "0", 24 }
    , minesLeft_{ font, "0", 24 }
    , active_{ true }
    , client_{ new LeaderboardClient("127.0.0.1") } {

    loadDifficulty();
    loadTextures();

    // меняем размер окна при переключении с начального
    window_->setSize({static_cast<unsigned int>(field_.rows()) * CELL_SIZE, static_cast<unsigned int>(field_.cols()) * CELL_SIZE + CELL_SIZE});
    FloatRect visibleArea({0.f, 0.f}, {static_cast<float>(field_.rows() * CELL_SIZE), static_cast<float>(field_.cols() * CELL_SIZE + CELL_SIZE)});
    window_->setView(View(visibleArea));

    time_.setFillColor(Color::Black);
    time_.setStyle(Text::Bold);

    minesLeft_.setFillColor(Color::Black);
    minesLeft_.setStyle(Text::Bold);
    minesLeft_.setPosition({ 10, 0 });

    nameInputText_ = new sf::Text(font, "", 24);
    nameInputText_->setFillColor(Color::Black);
    nameInputText_->setPosition({100, 200});

    namePromptText_ = new sf::Text(font, "Enter your name:", 20);
    namePromptText_->setFillColor(Color::Black);
    namePromptText_->setPosition({100, 150});

    leaderboardText_ = new sf::Text(font, "", 16);
    leaderboardText_->setFillColor(Color::White);
}

GameWindow::~GameWindow() {
    delete client_;
    delete nameInputText_;
    delete namePromptText_;
    delete leaderboardText_;
}

Difficulty GameWindow::loadDifficulty() {
    std::ifstream in(DIFFICULTY_FILE);
    Difficulty d{ Difficulties::Beginner };
    if (in.is_open()) {
        in >> d.rows;
        in >> d.cols;
        in >> d.mines;
    }
    return d;
}

void GameWindow::loadTextures() {
    for (size_t i{ 0 }; i < cellFiles.size(); ++i) {
        if (!cellTextures_[i].loadFromFile(cellFiles[i])) {
            std::cerr << "[GameWindow] Error with loading: " << cellFiles[i] << "\n";
        }
        cellTextures_[i].setSmooth(true);
    }
}

void GameWindow::run() {
    // начинаем новую игру
    field_.restart();
    while (active_) {
        eventHandler();
        render();
    }
}

void GameWindow::eventHandler() {
    while (const std::optional event{ window_->pollEvent() }) {
        if (waitingForName_) {
            if (event->is<Event::KeyPressed>()) {
                auto key = event->getIf<Event::KeyPressed>();
                if (key->scancode == sf::Keyboard::Scancode::Enter) {
                    if (!inputName_.empty()) {
                        waitingForName_ = false;
                        isSendingScore_ = true;   // ← ДОБАВЛЕНО
                        if (client_) {
                            std::cout << "[GAME] Sending score for: " << inputName_ << " time=" << seconds_ << "\n";
                            bool ok = client_->submitScore(inputName_, seconds_, getDifficultyString());
                            std::cout << "[DEBUG] submitScore returned: " << ok << "\n";
                        } else {
                            std::cout << "[DEBUG] client_ is NULL!\n";
                        }
                        isSendingScore_ = false;   // ← ДОБАВЛЕНО
                    }
                } else if (key->scancode == sf::Keyboard::Scancode::Backspace) {
                    if (!inputName_.empty()) {
                        inputName_.pop_back();
                    }
                } else if (key->scancode >= sf::Keyboard::Scancode::A && key->scancode <= sf::Keyboard::Scancode::Z) {
                    inputName_ += static_cast<char>('A' + (static_cast<int>(key->scancode) - static_cast<int>(sf::Keyboard::Scancode::A)));
                }
                nameInputText_->setString(inputName_ + "_");
            }
            return;
        }
        if (event->is<Event::KeyPressed>()) {
            auto key = event->getIf<Event::KeyPressed>();
            if (key->scancode == sf::Keyboard::Scancode::L ||
                key->scancode == sf::Keyboard::Scancode::Escape) {
                if (showingLeaderboard_) {
                    showingLeaderboard_ = false;
                } else if (client_ && !isSendingScore_) {
                    leaderboard_ = client_->getTopScores();
                    showingLeaderboard_ = true;
                }
                }
        }
        if (event->is<Event::Closed>()) {
            // to do
            active_ = false;
            window_->close();
        }
        if (event->is<Event::Resized>()) {
            // to do
        }

        // Получаем координаты курсора мышки относительно окна нашего приложения
        Vector2i pos{ Mouse::getPosition(*window_) };
        int x{ pos.x / CELL_SIZE };
        int y{ pos.y / CELL_SIZE - 1 }; // -1 так как y = 0 под таймер

        // Определяем, была ли нажата кнопка мыши (на клетку)?
        if (const auto* mouseButtonPressed{ event->getIf<Event::MouseButtonPressed>() }; mouseButtonPressed != nullptr && !showingLeaderboard_) {

            // Перезапуск игры
            if (resetWindowOpen_) {
                if (mouseButtonPressed->button == Mouse::Button::Left) {
                    if (rWindow_.inYesButton(pos)) {
                        resetWindowOpen_ = false;
                        field_.restart();
                        seconds_ = 0;
                        clock_.reset();
                        clock_.start();
                        gameWonSent_ = false;
                        waitingForName_ = false;
                        std::cout << "[DEBUG] Restarted via Yes. Flags reset.\n";
                    }
                    if (rWindow_.inNoButton(pos)) {
                        resetWindowOpen_ = false;;
                    }
                }
                return;
            }
            if (field_.state() == Field::State::lost) {
                if (mouseButtonPressed->button == Mouse::Button::Left && rButton_.in(pos)) {
                    field_.restart();
                    seconds_ = 0;
                    clock_.reset();
                    clock_.start();
                    gameWonSent_ = false;
                    waitingForName_ = false;
                    std::cout << "[DEBUG] Restarted after loss. Flags reset.\n";
                }
                return;
            }

            if (rButton_.in(pos)) {
                if (mouseButtonPressed->button == Mouse::Button::Left) {
                    resetWindowOpen_ = true;
                }
            }

            if (y >= 0) {
                // Если была нажата правая кнопка мыши, то открываем клетку или применяем аккорд
                if (mouseButtonPressed->button == Mouse::Button::Right) {
                    field_.reveal(x, y);
                }
                // Если была нажата левая кнопка мыши, то отображаем флажок или убираем его
                else if (mouseButtonPressed->button == Mouse::Button::Left) {
                    field_.flag(x, y);
                }
            }
        }
    }
    if (field_.state() == Field::State::won && !gameWonSent_) {
        std::cout << "[DEBUG] Win detected. gameWonSent_=" << gameWonSent_
                  << ", waitingForName_=" << waitingForName_ << "\n";
        gameWonSent_ = true;
        waitingForName_ = true;
        inputName_.clear();
        nameInputText_->setString("_");
        std::cout << "[GAME] Win detected! Waiting for name input...\n";
    }
}

void GameWindow::drawField() {
    for (int x{ 0 }; x < field_.rows(); ++x) {
        for (int y{ 0 }; y < field_.cols(); ++y) {
            int cellId{ 10 };
            if (field_.at(x, y).open()) {
                if (field_.at(x, y).mine()) {
                    if (field_.isExploded(x,y)) {
                        cellId = 12;
                    } else {
                        cellId = 9;
                    }
                } else {
                    cellId = field_.at(x, y).minesAround();
                }
            } else if (field_.at(x, y).flagged()) {
                cellId = 11;
            }
            if (cellId < 0 || cellId >= static_cast<int>(cellTextures_.size())) {
                cellId = 10;
            }

            Sprite cellSprite{ cellTextures_[cellId] };

            Vector2u texSize = cellTextures_[cellId].getSize();
            cellSprite.setScale(Vector2f{
                static_cast<float>(CELL_SIZE) / texSize.x,
                static_cast<float>(CELL_SIZE) / texSize.y
            });
            cellSprite.setPosition({
                static_cast<float>(x * CELL_SIZE),
                static_cast<float>((y * CELL_SIZE) + CELL_SIZE)
            });
            window_->draw(cellSprite);
        }
    }
}

void GameWindow::drawTimer() {
    if (seconds_ < 10) { time_.setString("00" + std::to_string(seconds_)); }
    else if (seconds_ < 100) { time_.setString("0" + std::to_string(seconds_)); }
    else if (seconds_ < 1000) { time_.setString(std::to_string(seconds_)); }
    else { time_.setString("999"); }

    time_.setPosition({ static_cast<float>(window_->getSize().x) - time_.getLocalBounds().size.x - 10, 0 });

    if (clock_.getElapsedTime().asSeconds() >= 1.0f && field_.state() == Field::State::playing) {
        ++seconds_;
        clock_.restart();
    }
    window_->draw(time_);
}

void GameWindow::drawMinesLeft() {
    minesLeft_.setString(std::to_string(field_.mines_ - field_.marked_));
    window_->draw(minesLeft_);
}

void GameWindow::render() {
    window_->clear(Color{ 192, 192, 192 });
    drawField();
    drawTimer();
    drawMinesLeft();
    if (field_.state() == Field::State::lost) {
        rButton_.setFace(ResetButton::Face::Lost);
    } else if (field_.state() == Field::State::won) {
        rButton_.setFace(ResetButton::Face::Won);
    } else if (Mouse::isButtonPressed(Mouse::Button::Left)) {
        rButton_.setFace(ResetButton::Face::Pressed);
    } else {
        rButton_.setFace(ResetButton::Face::Idle);
    }
    rButton_.draw();
    if (resetWindowOpen_) {
        rWindow_.draw();
    }
    if (showingLeaderboard_) {
        drawLeaderboard();
    }
    if (waitingForName_) {
        auto windowSize = window_->getSize();
        float boxWidth{ 200.f };
        float boxHeight{ 40.f };
        float boxX{ (windowSize.x - boxWidth) / 2.f };
        float boxY{ (windowSize.y - boxHeight) / 2.f };

        sf::RectangleShape inputBox({boxWidth, boxHeight});
        inputBox.setFillColor(Color::White);
        inputBox.setOutlineColor(Color::Black);
        inputBox.setOutlineThickness(2);
        inputBox.setPosition({boxX, boxY});
        window_->draw(inputBox);

        namePromptText_->setPosition({boxX + 10, boxY - 30});
        nameInputText_->setPosition({boxX + 10, boxY + 8});
        window_->draw(*namePromptText_);
        window_->draw(*nameInputText_);
    }

    window_->display();
}

std::string GameWindow::getDifficultyString() {
    if (field_.rows() == 9 && field_.cols() == 9 && field_.mines_ == 10) {
        return "Beginner";
    }
    else if (field_.rows() == 16 && field_.cols() == 16 && field_.mines_ == 40) {
        return "Intermediate";
    }
    else if (field_.rows() == 16 && field_.cols() == 30 && field_.mines_ == 99) {
       return "Expert";
    }
    return "Custom"; //его нет пока но может допилим
}

void GameWindow::drawLeaderboard() {
    auto windowSize = window_->getSize();
    float boxWidth{ 260.f };
    float boxHeight{ 320.f };
    float boxX{ (windowSize.x - boxWidth) / 2.f };
    float boxY{ (windowSize.y - boxHeight) / 2.f };

    sf::RectangleShape dim({static_cast<float>(windowSize.x), static_cast<float>(windowSize.y)});
    dim.setFillColor(Color(0, 0, 0, 150));
    window_->draw(dim);

    sf::RectangleShape panel({boxWidth, boxHeight});
    panel.setPosition({boxX, boxY});
    panel.setFillColor(Color(40, 40, 40));
    panel.setOutlineColor(Color::White);
    panel.setOutlineThickness(2);
    window_->draw(panel);

    sf::Text title(font, "TOP 10  [L/Esc]", 18);
    title.setFillColor(Color::Yellow);
    title.setPosition({boxX + 10, boxY + 8});
    window_->draw(title);

    std::string lines;
    if (leaderboard_.empty()) {
        lines = "No records yet";
    } else {
        for (size_t i{ 0 }; i < leaderboard_.size(); ++i) {
            lines += std::to_string(i + 1) + ". " + leaderboard_[i].name +
                     "  " + std::to_string(leaderboard_[i].time) + "s  " +
                     leaderboard_[i].difficulty + "\n";
        }
    }
    leaderboardText_->setString(lines);
    leaderboardText_->setPosition({boxX + 10, boxY + 40});
    window_->draw(*leaderboardText_);
}