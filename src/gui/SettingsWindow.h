#ifndef MINESWEEPER_SETTINGSWINDOW_H
#define MINESWEEPER_SETTINGSWINDOW_H

#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/Text.hpp"

namespace sf {
    class RenderWindow;
}

class SettingsWindow {
public:
    SettingsWindow(sf::RenderWindow*);
    void run();

private:
    void eventHandler();
    void drawBackButton();
    void render();
    bool inOption(int index, const sf::Text& text, int x, int y);
    bool inBeginner(int x, int y);
    bool inIntermediate(int x, int y);
    bool inExpert(int x, int y);

    sf::RenderWindow* window_{};
    std::array<sf::Text, 3> levels;
    std::array<sf::Text, 3> descriptions;
    std::array<sf::CircleShape, 3> outerCircles;
    int selectedIdx_{ 0 };
    static constexpr float startY_{ 130.f };
    static constexpr float rowSpacing_{ 70.f };
    static constexpr float textX_{ 55.f };
    static constexpr float circleX_{ 335.f };
    static constexpr float circleRadius_{ 9.f };
    bool active_{ false };
};

#endif //MINESWEEPER_SETTINGSWINDOW_H
