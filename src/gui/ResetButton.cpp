#include "ResetButton.h"

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window/Mouse.hpp>

using namespace sf;

ResetButton::ResetButton(RenderWindow* window)
    : window_{ window }
    , currentFace_{ Face::Idle } {

    const std::array<std::string, 5> faceFiles = {
        "assets/textures/new/smileface-1.png",     // 0 Idle
        "assets/textures/new/smilefacedown-1.png", // 1 Pressed
        "assets/textures/new/winface-1.png",       // 2 Won
        "assets/textures/new/lostface-1.png",      // 3 Lost
        "assets/textures/new/clickface-1.png"      // 4 Hover
    };

    for (size_t i = 0; i < faceFiles.size(); ++i) {
        if (!faces_[i].loadFromFile(faceFiles[i])) {
            std::cerr << "[ResetButton] Error with loading: " << faceFiles[i] << "\n";
        }
        faces_[i].setSmooth(true);
    }

    frame_.setSize({ BIN_SIZE, BIN_SIZE });
    frame_.setFillColor(Color{ 200, 200, 200 });
    frame_.setOutlineColor(Color{ 80, 80, 80 });
    frame_.setOutlineThickness(2.f);

    icon_ = std::make_unique<Sprite>(faces_[0]);
}

void ResetButton::setFace(Face face) {
    currentFace_ = face;
}

bool ResetButton::in(Vector2i mousePos) {
    return frame_.getGlobalBounds().contains(
        Vector2f{ static_cast<float>(mousePos.x), static_cast<float>(mousePos.y) });
}

void ResetButton::draw() {
    Vector2u win{ window_->getSize() };
    float cx{ static_cast<float>(win.x) / 2.f };

    frame_.setPosition({ cx - BIN_SIZE / 2.f, 0.f });
    window_->draw(frame_);

    Vector2i mouse{ Mouse::getPosition(*window_) };
    int idx{ static_cast<int>(currentFace_) };
    if (currentFace_ == Face::Idle && in(mouse)) {
        idx = static_cast<int>(Face::Hover);
    }

    icon_->setTexture(faces_[idx]);
    Vector2u texSize{ faces_[idx].getSize() };

    icon_->setScale(Vector2f{ BIN_SIZE / texSize.x, BIN_SIZE / texSize.y });
    icon_->setPosition({ cx - BIN_SIZE / 2.f, 0.f });
    window_->draw(*icon_);
}