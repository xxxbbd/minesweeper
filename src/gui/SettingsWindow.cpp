#include "SettingsWindow.h"

#include <SFML/Graphics.hpp>
#include <fstream>

#include "../game/Difficulty.h"

using namespace sf;

static const Font font{ "assets/fonts/Monaco.ttf" };

SettingsWindow::SettingsWindow(RenderWindow* window)
    : window_{ window }, beginner_{ font }, intermediate_{ font }, expert_{ font }, active_{ true } {}

void SettingsWindow::run() {
    while (active_) {
        eventHandler();
        render();
    }
}

void SettingsWindow::drawBackButton() {
    RectangleShape backButton(Vector2f(30.f, 30.f));
    backButton.setFillColor(Color::Black);
    backButton.setPosition({ 0.f, 0.f });
    window_->draw(backButton);
}

// to do
bool inBackButton(int x, int y) {
    return 0.f <= x && x <= 0.f + 30.f
            && 0.f <= y && y <= 0.f + 30.f;
}

void SettingsWindow::eventHandler() {
    while (const std::optional event{ window_->pollEvent() }) {
        if (event->is<Event::Closed>()) { window_->close(); }

        Vector2i pos = Mouse::getPosition(*window_);
        if (const auto* mouseButtonPressed { event->getIf<Event::MouseButtonPressed>() }; mouseButtonPressed) {
            if (mouseButtonPressed->button == Mouse::Button::Left) {
                if (inBackButton(pos.x, pos.y)) {
                    active_ = false;
                }
                if (inBeginner(pos.x, pos.y)) {
                    std::ofstream out("difficulty.txt");
                    Difficulty d{ Difficulties::Beginner };
                    out << d.rows << '\n';
                    out << d.cols << '\n';
                    out << d.mines << '\n';
                    out.close();
                    active_ = false;
                }
                if (inIntermediate(pos.x, pos.y)) {
                    std::ofstream out("difficulty.txt");
                    Difficulty d{ Difficulties::Intermediate };
                    out << d.rows << '\n';
                    out << d.cols << '\n';
                    out << d.mines << '\n';
                    out.close();
                    active_ = false;
                }
                if (inExpert(pos.x, pos.y)) {
                    std::ofstream out("difficulty.txt");
                    Difficulty d{ Difficulties::Expert };
                    out << d.rows << '\n';
                    out << d.cols << '\n';
                    out << d.mines << '\n';
                    out.close();
                    active_ = false;
                }
            }

        }
    }
}

bool inText(const Text& text, int x, int y) {
    float posX{ text.getPosition().x };
    float posY{ text.getPosition().y };
    float width{ text.getLocalBounds().size.x };
    float height{ text.getLocalBounds().size.y };
    return posX <= x && x <= posX + width && posY <= y && y <= posY + height;
}

bool SettingsWindow::inBeginner(int x, int y) {
    return inText(beginner_, x, y);
}

bool SettingsWindow::inIntermediate(int x, int y) {
    return inText(intermediate_, x, y);
}

bool SettingsWindow::inExpert(int x, int y) {
    return inText(expert_, x, y);
}

// to do
void SettingsWindow::render() {
    window_->clear(Color::White);
    RectangleShape settingsWindow(Vector2f(384.f, 384.f));
    settingsWindow.setFillColor(Color::White);
    settingsWindow.setPosition({ 0.f, 0.f });
    window_->draw(settingsWindow);

    const std::array<std::reference_wrapper<Text>, 3> texts{ beginner_, intermediate_, expert_ };
    constexpr std::array strings{ "Beginner", "Intermediate", "Expert" };
    int i{ 0 };
    for (auto text : texts) {
        text.get().setCharacterSize(32);
        text.get().setFillColor(Color::Black);
        text.get().setStyle(Text::Bold);
        text.get().setString(strings[i]);
        text.get().setPosition({ 100.f, 60.f + i * 50.f});
        ++i;
        window_->draw(text.get());
    }

    drawBackButton();
    window_->display();
}