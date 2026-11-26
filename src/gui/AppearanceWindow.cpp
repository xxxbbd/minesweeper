#include "AppearanceWindow.h"

#include <SFML/Graphics.hpp>

#include "GameWindow.h"
#include "SettingsWindow.h"

using namespace sf;

static const Font font{ "assets/fonts/Monaco.ttf" };

AppearanceWindow::AppearanceWindow()
    : window_{ VideoMode({384, 384}), "Minesweeper" }, settingsText_{ font, L"Настройки", 24 } {
    settingsText_.setFillColor(Color{ 202, 202, 202 });
}

void AppearanceWindow::run() {
    while (window_.isOpen()) {
        eventHandler();
        render();
    }
}

void AppearanceWindow::eventHandler() {
    while (const std::optional event { window_.pollEvent() }) {
        if (event->is<Event::Closed>()) { window_.close(); }

        Vector2i pos = Mouse::getPosition(window_);
        if (const auto* mouseButtonPressed { event->getIf<Event::MouseButtonPressed>() }; mouseButtonPressed) {

            if (mouseButtonPressed->button == Mouse::Button::Left && inSettingsButton(pos)) {
                SettingsWindow sWindow(&window_);
                sWindow.run();
            }
            else {
                GameWindow w(&window_);
                w.run();
            }
        }
    }
}

bool AppearanceWindow::inSettingsButton(Vector2i mousePos) {
    return settingsText_.getGlobalBounds().contains(Vector2f{ mousePos });
}

void AppearanceWindow::render() {
    window_.clear(Color{ 67, 67, 67 });

    Font font("assets/fonts/Monaco.ttf");
    Text startText(font);
    startText.setCharacterSize(32);
    startText.setFillColor(Color{ 202, 202, 202 });
    startText.setStyle(Text::Bold);
    startText.setString("GO?");

    FloatRect textBounds{ startText.getLocalBounds() };
    float textWidth { textBounds.size.x };
    float textHeight { textBounds.size.y };
    float x{ (static_cast<float>(window_.getSize().x) - textWidth) / 2.f };
    float y{ (static_cast<float>(window_.getSize().y) - textHeight) / 2.f };
    startText.setPosition({ x, y });

    FloatRect settingsBounds{ settingsText_.getLocalBounds() };
    float settingsWidth { settingsBounds.size.x };
    float settingsHeight { settingsBounds.size.y };
    float xX{ (static_cast<float>(window_.getSize().x) - settingsWidth) / 2.f - settingsBounds.position.x };
    float yY{ (static_cast<float>(window_.getSize().y) - settingsHeight) / 2.f + 60.f};
    settingsText_.setPosition({ xX, yY });

    window_.draw(startText);
    window_.draw(settingsText_);
    window_.display();
}
