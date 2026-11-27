#include "ResetButton.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window/Mouse.hpp>
#include <iostream>

using namespace sf;

ResetButton::ResetButton(RenderWindow* window): window_{ window },button_{ RADIUS },currentFace_{ Face::Idle } {
    const std::array<std::string, 5> faceFiles = {
        "assets/textures/smileface-1.png",     // 0 Idle
        "assets/textures/smilefacedown-1.png", // 1 Pressed
        "assets/textures/winface-1.png",       // 2 Won
        "assets/textures/lostface-1.png",      // 3 Lost
        "assets/textures/clickface-1.png"      // 4 Hover
    };

    for (size_t i = 0; i < faceFiles.size(); ++i) {
        if (!faces_[i].loadFromFile(faceFiles[i])) {
            std::cerr << "[ResetButton] Error with loading: " << faceFiles[i] << "\n";
        }
        faces_[i].setSmooth(true);
    }

    // ★ Создаём спрайт после загрузки текстур
    icon_ = std::make_unique<sf::Sprite>(faces_[0]);

    button_.setFillColor(Color{ 200, 200, 200 });
    button_.setOutlineColor(Color{ 60, 60, 60 });
    button_.setOutlineThickness(2.f);
}

void ResetButton::setFace(Face face) {
    currentFace_ = face;
}

bool ResetButton::in(Vector2i mousePos) {
    return button_.getGlobalBounds().contains(
        Vector2f{ static_cast<float>(mousePos.x), static_cast<float>(mousePos.y) });
}

void ResetButton::draw() {
    Vector2u win = window_->getSize();
    float cx = static_cast<float>(win.x) / 2.f;
    float cy = RADIUS;
    button_.setPosition({ cx - RADIUS, 0.f });
    window_->draw(button_);
    Vector2i mouse = Mouse::getPosition(*window_);
    int idx = static_cast<int>(currentFace_);
    if (currentFace_ == Face::Idle && in(mouse)) {
        idx = static_cast<int>(Face::Hover);
    }
    icon_->setTexture(faces_[idx]);
    Vector2u texSize = faces_[idx].getSize();
    icon_->setScale(Vector2f{ ICON_SIZE / texSize.x, ICON_SIZE / texSize.y });
    icon_->setPosition({ cx - ICON_SIZE / 2.f, cy - ICON_SIZE / 2.f });
    window_->draw(*icon_);  // ★ разыменовываем указатель
}