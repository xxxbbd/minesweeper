#include "GameWindow.h"

#include <SFML/Graphics.hpp>
#include <SFML/Window/Mouse.hpp>
#include <fstream>
#include <iostream>

using namespace sf;

static constexpr int CELL_SIZE{ 32 };
static const Font font{ "assets/fonts/Monaco.ttf" };

GameWindow::GameWindow(RenderWindow* window)
    : window_{ window }, rWindow_{ window }, rButton_{ window }, active_{ true } {

    // to do
    loadDifficulty();

    // меняем размер окна при переключении с начального
    window_->setSize({static_cast<unsigned int>(field_.rows()) * CELL_SIZE, static_cast<unsigned int>(field_.cols()) * CELL_SIZE + CELL_SIZE});
    FloatRect visibleArea({0.f, 0.f}, {static_cast<float>(field_.rows() * CELL_SIZE), static_cast<float>(field_.cols() * CELL_SIZE + CELL_SIZE)});
    window_->setView(View(visibleArea));

    const std::array<std::string, 13> cellFiles = {
        "assets/textures/new/celldown.png",   // 0  — открытая пустая
    "assets/textures/new/cell1.png",      // 1
    "assets/textures/new/cell2.png",      // 2
    "assets/textures/new/cell3.png",      // 3
    "assets/textures/new/cell4.png",      // 4
    "assets/textures/new/cell5.png",      // 5
    "assets/textures/new/cell6.png",      // 6
    "assets/textures/new/cell7.png",      // 7
    "assets/textures/new/cell8.png",      // 8
    "assets/textures/new/cellmine.png",   // 9  — мина
    "assets/textures/new/cellup.png",     // 10 — закрытая
    "assets/textures/new/cellflag.png",    // 11 — флаг
        "assets/textures/new/falsemine.png",    // 12 — взорванная мина
    };
    for (size_t i = 0; i<cellFiles.size(); ++i) {
       if (!cellTextures_[i].loadFromFile(cellFiles[i])) {
          std::cerr << "[GameWindow] Error with loading: " << cellFiles[i] << "\n";
       }
        cellTextures_[i].setSmooth(true);
    }
}

void GameWindow::loadDifficulty() {
    std::ifstream in(DIFFICULTY_FILE);
    if (in.is_open()) {
        in >> difficulty_.rows;
        in >> difficulty_.cols;
        in >> difficulty_.mines;
    } else {
        difficulty_ = Difficulties::Beginner;
    }
    field_ = { difficulty_.rows, difficulty_.cols, difficulty_.mines };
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
        if (event->is<Event::Closed>()) {
            // to do
            active_ = false;
            window_->close();
        }
        if (event->is<Event::Resized>()) {
            // to do
        }

        // Получаем координаты курсора мышки относительно окна нашего приложения
        Vector2i pos = Mouse::getPosition(*window_);
        int x = pos.x / CELL_SIZE;
        int y = pos.y / CELL_SIZE - 1; // -1 так как y = 0 под таймер

        // Определяем, была ли нажата кнопка мыши (на клетку)?
        if (const auto* mouseButtonPressed{ event->getIf<Event::MouseButtonPressed>() }; mouseButtonPressed != nullptr) {

            // Перезапуск игры
            if (resetWindowOpen_) {
                if (mouseButtonPressed->button == Mouse::Button::Left) {
                    if (rWindow_.inYesButton(pos)) {
                        resetWindowOpen_ = false;
                        field_.restart();
                        seconds_ = 0;
                        clock_.reset();
                        clock_.start();
                    }
                    if (rWindow_.inNoButton(pos)) {
                        resetWindowOpen_ = false;;
                    }
                }
                return;
            }

            // Перезапуск игры
            if (field_.state() == Field::State::lost) {
                if (mouseButtonPressed->button == Mouse::Button::Left && rButton_.in(pos)) {
                    field_.restart();
                    seconds_ = 0;
                    clock_.reset();
                    clock_.start();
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
}

void GameWindow::drawField() {
    for (int x = 0; x < field_.rows(); ++x) {
        for (int y = 0; y < field_.cols(); ++y) {
            int cellId = 10;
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

            sf::Sprite cellSprite(cellTextures_[cellId]);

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
    Text timeText(font);
    timeText.setCharacterSize(24);
    timeText.setFillColor(Color::Black);
    timeText.setStyle(Text::Bold);

    if (seconds_ < 10) { timeText.setString("00" + std::to_string(seconds_)); }
    else if (seconds_ < 100) { timeText.setString("0" + std::to_string(seconds_)); }
    else if (seconds_ < 1000) { timeText.setString(std::to_string(seconds_)); }
    else { timeText.setString("999"); }

    FloatRect textBounds{ timeText.getLocalBounds() };
    float textWidth { textBounds.size.x };
    Vector2u windowSize { window_->getSize() };
    float x{ static_cast<float>(windowSize.x) - textWidth - 10};
    float y{ 0 };
    timeText.setPosition({ x, y });  // Позиция на экране

    if (clock_.getElapsedTime().asSeconds() >= 1.0f && field_.state() == Field::State::playing) {
        ++seconds_;
        clock_.restart(); // Перезапускаем таймер
    }
    window_->draw(timeText);
}

void GameWindow::drawMinesLeft() {
    Text minesText(font);
    minesText.setCharacterSize(24);
    minesText.setFillColor(Color::Black);
    minesText.setStyle(Text::Bold);
    minesText.setString(std::to_string(field_.mines_ - field_.marked_));
    float x{ 10 };
    float y{ 0 };
    minesText.setPosition({ x, y });

    window_->draw(minesText);
}

void GameWindow::render() {
    window_->clear(Color{ 167, 167, 167 });
    drawField();
    drawTimer();
    drawMinesLeft();
    if (field_.state() == Field::State::lost) {
        rButton_.setFace(ResetButton::Face::Lost);
    } else if (field_.state() == Field::State::won) {
        rButton_.setFace(ResetButton::Face::Won);
    } else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
        rButton_.setFace(ResetButton::Face::Pressed);
    } else {
        rButton_.setFace(ResetButton::Face::Idle);
    }
    rButton_.draw();
    if (resetWindowOpen_) {
        rWindow_.draw();
    }
    window_->display();
}