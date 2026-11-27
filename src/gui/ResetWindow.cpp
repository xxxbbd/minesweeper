#include "ResetWindow.h"
#include <SFML/Graphics.hpp>
#include <iostream>

using namespace sf;

namespace {
    const Color OVERLAY(0, 0, 0, 120);
    const Color PANEL_FILL(250, 250, 250);
    const Color PANEL_BORDER(35, 40, 55);
    const Color SHADOW(0, 0, 0, 70);
    const Color HEADER(53, 68, 96);
    const Color YES_NORMAL(60, 160, 90);
    const Color YES_HOVER(80, 195, 115);
    const Color NO_NORMAL(205, 85, 85);
    const Color NO_HOVER(230, 110, 110);
    const Color TEXT_DARK(30, 34, 45);
}

ResetWindow::ResetWindow(RenderWindow* window): window_{ window },font_{},titleText_{ font_ }, questionText_{ font_ },yesText_{ font_ }, noText_{ font_ } {
    if (!font_.openFromFile("assets/fonts/Monaco.ttf")) {
        std::cerr << "[ResetWindow] Font not found!\n";
    }
    panel_.setSize({ PANEL_W, PANEL_H });
    panel_.setFillColor(PANEL_FILL);
    panel_.setOutlineColor(PANEL_BORDER);
    panel_.setOutlineThickness(3.f);

    header_.setSize({ PANEL_W - 6.f, HEADER_H });
    header_.setFillColor(HEADER);

    divider_.setSize({ PANEL_W - 40.f, 2.f });
    divider_.setFillColor(Color(35, 40, 55, 70));

    yesButton_.setSize({ BTN_W, BTN_H });
    yesButton_.setFillColor(YES_NORMAL);
    yesButton_.setOutlineColor(PANEL_BORDER);
    yesButton_.setOutlineThickness(2.f);

    noButton_.setSize({ BTN_W, BTN_H });
    noButton_.setFillColor(NO_NORMAL);
    noButton_.setOutlineColor(PANEL_BORDER);
    noButton_.setOutlineThickness(2.f);

    titleText_.setString(L"Сброс игры");
    titleText_.setCharacterSize(18);
    titleText_.setStyle(Text::Bold);
    titleText_.setFillColor(Color::White);

    questionText_.setString(L"Вы хотите прекратить текущую игру?");
    questionText_.setCharacterSize(12);
    questionText_.setFillColor(TEXT_DARK);

    yesText_.setString(L"Да");
    yesText_.setCharacterSize(16);
    yesText_.setStyle(Text::Bold);
    yesText_.setFillColor(Color::White);

    noText_.setString(L"Нет");
    noText_.setCharacterSize(16);
    noText_.setStyle(Text::Bold);
    noText_.setFillColor(Color::White);
}

void ResetWindow::centerText(Text& text, float cx, float cy) {
    FloatRect b = text.getLocalBounds();
    text.setOrigin(Vector2f{b.position.x + b.size.x / 2.f,b.position.y + b.size.y / 2.f});
    text.setPosition({ cx, cy });
}

void ResetWindow::drawWindow() {
    Vector2u winSize = window_->getSize();
    float cx = static_cast<float>(winSize.x) / 2.f;
    float cy = static_cast<float>(winSize.y) / 2.f;
    Vector2f panelPos{ cx - PANEL_W / 2.f, cy - PANEL_H / 2.f };

    RectangleShape overlay;
    overlay.setSize({ static_cast<float>(winSize.x), static_cast<float>(winSize.y) });
    overlay.setFillColor(OVERLAY);
    window_->draw(overlay);

    shadow_.setSize({ PANEL_W, PANEL_H });
    shadow_.setFillColor(SHADOW);
    shadow_.setPosition({ panelPos.x + 6.f, panelPos.y + 8.f });
    window_->draw(shadow_);

    panel_.setPosition(panelPos);
    window_->draw(panel_);

    header_.setPosition({ panelPos.x + 3.f, panelPos.y + 3.f });
    window_->draw(header_);
}

void ResetWindow::drawText() {
    Vector2u winSize = window_->getSize();
    float cx = static_cast<float>(winSize.x) / 2.f;
    float cy = static_cast<float>(winSize.y) / 2.f;
    Vector2f panelPos{ cx - PANEL_W / 2.f, cy - PANEL_H / 2.f };

    centerText(titleText_, panelPos.x + PANEL_W / 2.f,panelPos.y + 3.f + HEADER_H / 2.f);

    float buttonsY = panelPos.y + PANEL_H - BTN_H - 16.f;
    centerText(questionText_, panelPos.x + PANEL_W / 2.f,panelPos.y + HEADER_H + (PANEL_H - HEADER_H - BTN_H) / 2.f + 4.f);

    divider_.setPosition({ panelPos.x + 20.f, buttonsY - 16.f });
    window_->draw(divider_);

    float gap = 28.f;
    float bx = panelPos.x + (PANEL_W - (BTN_W * 2 + gap)) / 2.f;
    yesButton_.setPosition({ bx, buttonsY });
    noButton_.setPosition({ bx + BTN_W + gap, buttonsY });

    centerText(yesText_, bx + BTN_W / 2.f, buttonsY + BTN_H / 2.f);
    centerText(noText_, bx + BTN_W + gap + BTN_W / 2.f, buttonsY + BTN_H / 2.f);

    Vector2i mouse = Mouse::getPosition(*window_);
    Vector2f m{ static_cast<float>(mouse.x), static_cast<float>(mouse.y) };
    yesButton_.setFillColor(yesButton_.getGlobalBounds().contains(m) ? YES_HOVER : YES_NORMAL);
    noButton_.setFillColor(noButton_.getGlobalBounds().contains(m) ? NO_HOVER : NO_NORMAL);

    window_->draw(yesButton_);
    window_->draw(noButton_);
    window_->draw(titleText_);
    window_->draw(questionText_);
    window_->draw(yesText_);
    window_->draw(noText_);
}

bool ResetWindow::inYesButton(Vector2i mousePos) const {
    return yesButton_.getGlobalBounds().contains(
        Vector2f{ static_cast<float>(mousePos.x), static_cast<float>(mousePos.y) });
}

bool ResetWindow::inNoButton(Vector2i mousePos) const {
    return noButton_.getGlobalBounds().contains(
        Vector2f{ static_cast<float>(mousePos.x), static_cast<float>(mousePos.y) });
}

bool ResetWindow::inYesButton(int x, int y) const {
    return inYesButton(Vector2i{ x, y });
}

bool ResetWindow::inNoButton(int x, int y) const {
    return inNoButton(Vector2i{ x, y });
}

void ResetWindow::draw() {
    drawWindow();
    drawText();
}