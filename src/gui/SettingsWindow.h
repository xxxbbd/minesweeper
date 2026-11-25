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
    bool inBeginner(int x, int y);
    bool inIntermediate(int x, int y);
    bool inExpert(int x, int y);

    sf::RenderWindow* window_{};
    sf::Text beginner_;
    sf::Text intermediate_;
    sf::Text expert_;
    bool active_{ false };
};


#endif //MINESWEEPER_SETTINGSWINDOW_H
