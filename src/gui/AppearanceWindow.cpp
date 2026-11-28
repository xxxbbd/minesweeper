#include "AppearanceWindow.h"

#include <fstream>
#include <string>
#include <SFML/Graphics.hpp>

#include "GameWindow.h"
#include "SettingsWindow.h"
#include "../game/Difficulty.h"

using namespace sf;

namespace {
    const Font font{ "assets/fonts/Monaco.ttf" };
}

void centerTextInRect(Text& text, const FloatRect& rect) {
    FloatRect bounds{ text.getLocalBounds() };
    text.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
    });
    text.setPosition({
        rect.position.x + rect.size.x / 2.f,
        rect.position.y + rect.size.y / 2.f
    });
}

AppearanceWindow::AppearanceWindow()
    : window_{ VideoMode({ 400, 400 }), "Minesweeper" }
    , titleText_{ font, L"Сапёр", 64 }
    , goText_{ font, "GO", 34 }
    , difficultyText_{ font, Difficulties::levels[Difficulties::Type::beginner], 13 }
    , settingsText_{ font, L"НАСТРОЙКИ", 18 } {

    if (!backgroundTexture_.loadFromFile("assets/textures/start.jpg")) {
        // to do
    }

    const float windowWidth{ static_cast<float>(window_.getSize().y) };
    constexpr float hitBoxWidth{ 200.f };
    const float hitBoxX{ (windowWidth - hitBoxWidth) / 2.f};

    // заголовок
    titleText_.setFillColor(Color{ 202, 202, 202 });
    titleText_.setStyle(Text::Bold);
    centerTextInRect(titleText_, FloatRect({ 0.f, 28.f }, { windowWidth, 50.f }));

    // GO
    goBox_.setSize({ hitBoxWidth, 136.f });
    goBox_.setPosition({ hitBoxX, 100.f });
    goBox_.setFillColor(Color{ 85, 85, 85 });
    goBox_.setOutlineThickness(1.f);
    goBox_.setOutlineColor(Color{ 105, 105, 105 });

    goText_.setFillColor(Color{ 225, 225, 225 });
    goText_.setStyle(Text::Bold);
    centerTextInRect(goText_, goBox_.getGlobalBounds());

    // сложность
    difficultyBox_.setSize({ hitBoxWidth, 32.f });
    difficultyBox_.setPosition({ hitBoxX, 236.f });
    difficultyBox_.setFillColor(Color{ 76, 76, 76 });
    difficultyBox_.setOutlineThickness(1.f);
    difficultyBox_.setOutlineColor(Color{ 105, 105, 105 });

    difficultyText_.setFillColor(Color{ 180, 180, 180 });
    updateDifficulty();

    // настройки
    settingsBox_.setSize({ hitBoxWidth, 48.f });
    settingsBox_.setPosition({ hitBoxX, 286.f });
    settingsBox_.setFillColor(Color{ 85, 85, 85 });
    settingsBox_.setOutlineThickness(1.f);
    settingsBox_.setOutlineColor(Color{ 105, 105, 105 });

    settingsText_.setFillColor(Color{ 210, 210, 210 });
    settingsText_.setStyle(Text::Bold);
    centerTextInRect(settingsText_, settingsBox_.getGlobalBounds());
}

void AppearanceWindow::updateDifficulty() {
    std::ifstream in(DIFFICULTY_FILE);
    auto type{ Difficulties::Type::beginner };
    Difficulty d{};
    if (in >> d.rows >> d.cols >> d.mines) {
        if (d.mines == Difficulties::Intermediate.mines) { type = Difficulties::Type::intermediate; }
        if (d.mines == Difficulties::Expert.mines) { type = Difficulties::Type::expert; }
    }
    difficultyText_.setString((std::wstring{ Difficulties::levels[type] }) + ": " + std::to_string(d.rows) + "x" + std::to_string(d.cols));
    centerTextInRect(difficultyText_, difficultyBox_.getGlobalBounds());
}

void AppearanceWindow::run() {
    while (window_.isOpen()) {
        eventHandler();
        render();
    }
}

void AppearanceWindow::eventHandler() {
    while (const std::optional event{ window_.pollEvent() }) {

        if (event->is<Event::Closed>()) {
            window_.close();
        }

        Vector2i pos{ Mouse::getPosition(window_) };
        if (const auto* mouseButtonPressed{ event->getIf<Event::MouseButtonPressed>() }; mouseButtonPressed) {
            if (mouseButtonPressed->button == Mouse::Button::Left) {
                if (inSettingsButton(pos)) {
                    SettingsWindow w(&window_);
                    w.run();
                    updateDifficulty();
                }
                if (inGoButton(pos)) {
                    GameWindow w(&window_);
                    w.run();
                }
            }
        }
    }
}

bool AppearanceWindow::inGoButton(Vector2i mousePos) const {
    Vector2f p{ mousePos };
    return goBox_.getGlobalBounds().contains(p) || difficultyBox_.getGlobalBounds().contains(p);
}

bool AppearanceWindow::inSettingsButton(Vector2i mousePos) const {
    return settingsBox_.getGlobalBounds().contains(Vector2f{ mousePos });
}

void AppearanceWindow::render() {
    window_.clear(Color{ 67, 67, 67 });

    Sprite s{ backgroundTexture_ };
    window_.draw(s);

    window_.draw(titleText_);
    window_.draw(goBox_);
    window_.draw(difficultyBox_);
    window_.draw(goText_);
    window_.draw(difficultyText_);
    window_.draw(settingsBox_);
    window_.draw(settingsText_);

    window_.display();
}