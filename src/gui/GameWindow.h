#ifndef MINESWEEPER_GAMEWINDOW_H
#define MINESWEEPER_GAMEWINDOW_H

#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Clock.hpp>
#include "../game/Field.h"
#include "../game/Difficulty.h"
#include "ResetWindow.h"
#include "ResetButton.h"
#include <array>

namespace sf {
    class RenderWindow;
}

class GameWindow {
public:
    explicit GameWindow(sf::RenderWindow*);
    void run();

private:
    void eventHandler();
    void drawField();
    void drawTimer();
    void drawMinesLeft();
    void loadDifficulty();
    void render();

    Difficulty difficulty_{};
    Field field_{ 0, 0, 0 };
    sf::RenderWindow* window_{};
    sf::Clock clock_{};
    ResetWindow rWindow_;
    std::array<sf::Texture, 13> cellTextures_;
    ResetButton rButton_;
    int seconds_{ 0 };
    bool resetWindowOpen_{ false };
    bool active_{ false };
};

#endif //MINESWEEPER_GAMEWINDOW_H