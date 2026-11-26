#ifndef MINESWEEPER_SETTINGSWINDOW_H
#define MINESWEEPER_SETTINGSWINDOW_H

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
    sf::Text beginner_;
    sf::Text intermediate_;
    sf::Text expert_;
    int selectedIdx_{ 0 };
    static constexpr float startY_{ 120.f };
    static constexpr float rowSpacing_{ 55.f };
    static constexpr float textX_{ 65.f };
    static constexpr float circleX_{ 315.f };
    static constexpr float circleRadius_{ 9.f };
    bool active_{ false };
};

#endif //MINESWEEPER_SETTINGSWINDOW_H
