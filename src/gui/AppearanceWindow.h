#ifndef MINESWEEPER_APPEARANCEWINDOW_H
#define MINESWEEPER_APPEARANCEWINDOW_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/Texture.hpp"

class AppearanceWindow {
public:
    AppearanceWindow();
    void run();

private:
    void eventHandler();
    bool inGoButton(sf::Vector2i mousePos) const;
    bool inSettingsButton(sf::Vector2i mousePos) const;
    void updateDifficulty();
    void render();

    sf::RenderWindow window_{};
    sf::RectangleShape goBox_{};
    sf::RectangleShape difficultyBox_{};
    sf::RectangleShape settingsBox_{};
    sf::Text titleText_;
    sf::Text goText_;
    sf::Text difficultyText_;
    sf::Text settingsText_;
    sf::Texture backgroundTexture_{};
};

#endif //MINESWEEPER_APPEARANCEWINDOW_H
