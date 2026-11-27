#ifndef MINESWEEPER_RESETWINDOW_H
#define MINESWEEPER_RESETWINDOW_H

#include "SFML/Graphics/Text.hpp"
#include "SFML/Graphics//Font.hpp"
#include "SFML/Graphics/RectangleShape.hpp"

namespace sf {
    class RenderWindow;
}

class ResetWindow {
public:
    explicit ResetWindow(sf::RenderWindow*);
    void draw();
    bool inYesButton(sf::Vector2i mousePos) const;
    bool inNoButton(sf::Vector2i mousePos) const;
    bool inYesButton(int x, int y) const;
    bool inNoButton(int x, int y) const;

private:
    void drawWindow();
    void drawText();
    static void centerText(sf::Text& text, float cx, float cy);
    sf::RenderWindow* window_{};
    sf::Font font_;

    sf::RectangleShape shadow_;
    sf::RectangleShape panel_;
    sf::RectangleShape header_;
    sf::RectangleShape divider_;
    sf::RectangleShape yesButton_;
    sf::RectangleShape noButton_;

    sf::Text titleText_;
    sf::Text questionText_;
    sf::Text yesText_;
    sf::Text noText_;

    static constexpr float PANEL_W = 270.f;
    static constexpr float PANEL_H = 210.f;
    static constexpr float HEADER_H = 44.f;
    static constexpr float BTN_W = 110.f;
    static constexpr float BTN_H = 40.f;
};

#endif //MINESWEEPER_RESETWINDOW_H