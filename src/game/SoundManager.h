#ifndef MINESWEEPER_SOUNDMANAGER_H
#define MINESWEEPER_SOUNDMANAGER_H

#include <SFML/Audio.hpp>
#include <iostream>
#include <filesystem>
#include <memory>

class SoundManager {
public:
    static SoundManager& getInstance() {
        static SoundManager instance;
        return instance;
    }
    void playClick() { playOne(clickSound_); }
    void playFlag()  { playOne(flagSound_); }
    void playExp()   { playOne(expSound_); }
    void playWin()   { playOne(winSound_); }

private:
    void playOne(std::unique_ptr<sf::Sound>& sound) {
        if (sound) {
            sound->stop();
            sound->play();
        }
    }
    SoundManager() {
        loadBuffer(clickBuf_, "assets/sounds/click.wav", "Click");
        loadBuffer(flagBuf_,  "assets/sounds/tick.wav",  "Flag");
        loadBuffer(expBuf_,   "assets/sounds/lose.wav",  "Lose");
        loadBuffer(winBuf_,   "assets/sounds/win.wav",   "Win");
        clickSound_ = std::make_unique<sf::Sound>(clickBuf_);
        flagSound_  = std::make_unique<sf::Sound>(flagBuf_);
        expSound_   = std::make_unique<sf::Sound>(expBuf_);
        winSound_   = std::make_unique<sf::Sound>(winBuf_);
    }

    void loadBuffer(sf::SoundBuffer& buffer, const std::string& path, const std::string name) {
        if (!buffer.loadFromFile(path)) {
            std::cerr << "[SOUND ERROR] No download: " << name
                      << " from " << std::filesystem::absolute(path).string() << std::endl;
        } else {
            std::cout << "[SOUND OK] Download successful: " << name << std::endl;
        }
    }
    sf::SoundBuffer clickBuf_, flagBuf_, expBuf_, winBuf_;
    std::unique_ptr<sf::Sound> clickSound_, flagSound_, expSound_, winSound_;
};

#endif // MINESWEEPER_SOUNDMANAGER_H
