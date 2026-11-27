#ifndef MINESWEEPER_RESETBUTTON_H
#define MINESWEEPER_RESETBUTTON_H

#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/Texture.hpp"
#include "SFML/Graphics/Sprite.hpp"
#include <array>
#include <memory>

namespace sf {
    class RenderWindow;
}

class ResetButton {
public:
    enum class Face { Idle = 0, Pressed = 1, Won = 2, Lost = 3, Hover = 4 };
    explicit ResetButton(sf::RenderWindow*);
    void draw();
    void setFace(Face face);
    bool in(sf::Vector2i mousePos);

private:
    sf::RenderWindow* window_{};
    sf::CircleShape button_{};
    std::unique_ptr<sf::Sprite> icon_{};
    std::array<sf::Texture, 5> faces_{};
    Face currentFace_;
    sf::Texture resetTexture_{};

    static constexpr float RADIUS = 16.0f;
    static constexpr float ICON_SIZE = 30.0f;
};

#endif //MINESWEEPER_RESETBUTTON_H