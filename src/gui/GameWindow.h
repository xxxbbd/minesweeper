#ifndef MINESWEEPER_GAMEWINDOW_H
#define MINESWEEPER_GAMEWINDOW_H

#include <array>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Clock.hpp>
#include "ResetButton.h"
#include "ResetWindow.h"
#include "../game/Difficulty.h"
#include "../game/Field.h"
#include "../game/LeaderboardClient.h"

namespace sf {
    class RenderWindow;
}

class GameWindow {
public:
    explicit GameWindow(sf::RenderWindow*);
    ~GameWindow();
    void run();

private:
    void eventHandler();
    void drawField();
    void drawTimer();
    void drawMinesLeft();

    Difficulty loadDifficulty();
    void loadTextures();
    void render();

    Field field_{ 0, 0, 0 };
    sf::RenderWindow* window_{};
    sf::Clock clock_{};
    ResetWindow rWindow_;
    std::array<sf::Texture, 13> cellTextures_;
    ResetButton rButton_;
    sf::Text time_;
    sf::Text minesLeft_;
    int seconds_{ 0 };
    bool resetWindowOpen_{ false };
    bool active_{ false };
    LeaderboardClient* client_{ nullptr };
    bool gameWonSent_{ false };
    std::string getDifficultyString();
    bool waitingForName_ { false };
    std::string inputName_;
    sf::Text* nameInputText_{ nullptr };
    sf::Text* namePromptText_{ nullptr };
    bool showingLeaderboard_{ false };
    bool isSendingScore_{ false };
    std::vector<ScoreEntry> leaderboard_;
    sf::Text* leaderboardText_{ nullptr };
    void drawLeaderboard();
};

#endif //MINESWEEPER_GAMEWINDOW_H