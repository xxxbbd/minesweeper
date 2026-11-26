#ifndef MINESWEEPER_APPEARANCEWINDOW_H
#define MINESWEEPER_APPEARANCEWINDOW_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>

class AppearanceWindow {
public:
    AppearanceWindow();
    void run();

private:
    void eventHandler();
    bool inSettingsButton(sf::Vector2i mousePos);
    void render();

    sf::RenderWindow window_{};
    sf::Text settingsText_;
};

#endif //MINESWEEPER_APPEARANCEWINDOW_H
