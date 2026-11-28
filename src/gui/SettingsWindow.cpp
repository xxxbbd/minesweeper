#include "SettingsWindow.h"

#include <array>
#include <fstream>
#include <SFML/Graphics.hpp>

#include "../game/Difficulty.h"

using namespace sf;

namespace {
   const Font font{ "assets/fonts/Monaco.ttf" };
}

int loadSelectedDifficulty() {
    std::ifstream in(DIFFICULTY_FILE);
    if (Difficulty d{}; in >> d.rows >> d.cols >> d.mines) {
        if (d.mines == Difficulties::Intermediate.mines) {
            return 1;
        }
        if (d.mines == Difficulties::Expert.mines) {
            return 2;
        }
    }
    return 0;
}

void saveDifficulty(const Difficulty& d) {
    std::ofstream out(DIFFICULTY_FILE);
    out << d.rows << '\n' << d.cols << '\n' << d.mines << '\n';
}

SettingsWindow::SettingsWindow(RenderWindow* window)
    : window_{ window }
    , levels{ font, font, font }
    , descriptions{ font, font, font }
    , selectedIdx_{ loadSelectedDifficulty() }
    , active_{ true } {

    for (auto t: Difficulties::types) {
        Text& currentText{ levels[t] };
        currentText.setCharacterSize(24);
        currentText.setFillColor(Color{202, 202, 202});
        currentText.setString(Difficulties::levels[t]);
        float rowY{ startY_ + t * rowSpacing_ };
        currentText.setPosition({textX_, rowY});

        Text& descText{ descriptions[t] };
        descText.setCharacterSize(11);
        descText.setFillColor(Color{202, 202, 202});
        descText.setString(Difficulties::descriptions[t]);
        descText.setPosition({textX_, rowY + 26.f});

        FloatRect titleLocal{ currentText.getLocalBounds() };
        FloatRect descLocal{ descText.getLocalBounds() };
        float blockTop{ rowY + titleLocal.position.y };
        float blockBottom{ rowY + 26.f + descLocal.position.y + descLocal.size.y };
        float centerY{ (blockTop + blockBottom) / 2.f };

        CircleShape& outerCircle{ outerCircles[t] };
        outerCircle.setRadius(circleRadius_);
        outerCircle.setOrigin({ circleRadius_, circleRadius_ });
        outerCircle.setPosition({ circleX_, centerY });
        outerCircle.setFillColor(Color::Transparent);
        outerCircle.setOutlineThickness(2.f);
        outerCircle.setOutlineColor(Color{202, 202, 202});
    }
}

void SettingsWindow::run() {
    while (active_ && window_->isOpen()) {
        eventHandler();
        render();
    }
}

void SettingsWindow::drawBackButton() {
    Text backArrow(font, "<", 24);
    backArrow.setFillColor(Color{ 202, 202, 202 });
    backArrow.setStyle(Text::Bold);
    FloatRect bounds{ backArrow.getLocalBounds() };
    backArrow.setPosition(
        {
            12.f + (32.f - bounds.size.x) / 2.f - bounds.position.x,
            12.f + (32.f - bounds.size.y) / 2.f - bounds.position.y
        });
    window_->draw(backArrow);
}

bool inBackButton(int x, int y) {
    return FloatRect({ 12.f, 12.f }, { 32.f, 32.f }).contains({ static_cast<float>(x), static_cast<float>(y) });
}

void SettingsWindow::eventHandler() {
    while (const std::optional event{ window_->pollEvent() }) {
        if (event->is<Event::Closed>()) {
            window_->close();
        }
        Vector2i pos = Mouse::getPosition(*window_);
        if (const auto* mouseButtonPressed{ event->getIf<Event::MouseButtonPressed>() }; mouseButtonPressed) {
            if (mouseButtonPressed->button == Mouse::Button::Left) {
                if (inBackButton(pos.x, pos.y)) {
                    active_ = false;
                }
                if (inBeginner(pos.x, pos.y)) {
                    selectedIdx_ = 0;
                    saveDifficulty(Difficulties::Beginner);
                }
                if (inIntermediate(pos.x, pos.y)) {
                    selectedIdx_ = 1;
                    saveDifficulty(Difficulties::Intermediate);
                }
                if (inExpert(pos.x, pos.y)) {
                    selectedIdx_ = 2;
                    saveDifficulty(Difficulties::Expert);
                }
            }
        }
    }
}

bool SettingsWindow::inOption(int index, const Text& text, int x, int y) {
    FloatRect textBounds{ text.getGlobalBounds() };
    float left{ textX_ - 8.f };
    float right{ circleX_ + circleRadius_ + 8.f };

    float rowY{ startY_ + static_cast<float>(index) * rowSpacing_ };
    float top{ textBounds.position.y - 6.f };
    float bottom{ rowY + 44.f };

    FloatRect hitBox({ left, top }, { right - left, bottom - top });
    return hitBox.contains(Vector2f(static_cast<float>(x), static_cast<float>(y)));
}

bool SettingsWindow::inBeginner(int x, int y) { return inOption(0, levels[0], x, y); }
bool SettingsWindow::inIntermediate(int x, int y) { return inOption(1, levels[1], x, y); }
bool SettingsWindow::inExpert(int x, int y) { return inOption(2, levels[2], x, y); }

void SettingsWindow::render() {
    window_->clear(Color{ 67, 67, 67 });

    Text title{ font, L"Уровень сложности:", 24 };
    title.setFillColor(Color{ 202, 202, 202 });
    FloatRect titleBounds{ title.getLocalBounds() };
    title.setPosition({(static_cast<float>(window_->getSize().x) - titleBounds.size.x) / 2.f - titleBounds.position.x, 65.f});
    window_->draw(title);

    for (auto t : Difficulties::types) {
        window_->draw(levels[t]);
        window_->draw(descriptions[t]);
        window_->draw(outerCircles[t]);
        if (t == selectedIdx_) {
            float innerRadius{ 5.5f };
            CircleShape innerCircle(innerRadius);
            innerCircle.setOrigin({ innerRadius, innerRadius });
            innerCircle.setPosition({ circleX_, outerCircles[t].getPosition().y });
            innerCircle.setFillColor(Color{ 202, 202, 202 });
            window_->draw(innerCircle);
        }
    }

    drawBackButton();
    window_->display();
}