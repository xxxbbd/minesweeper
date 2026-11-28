#include <SFML/Network.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

static constexpr unsigned short PORT{ 54000 };
static const std::string SCORES_FILE{ "scores.txt" };

struct Score {
    std::string name;
    int time;
    std::string difficulty;
};

std::vector<Score> loadScores() {
    std::vector<Score> scores;
    std::ifstream file(SCORES_FILE);
    if (!file.is_open()) {
        return scores;
    }
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        auto p1{ line.find('|') };
        auto p2{ line.find('|', p1 + 1) };
        if (p1 == std::string::npos || p2 == std::string::npos) continue;
        Score s;
        s.name = line.substr(0, p1);
        try {
            s.time = std::stoi(line.substr(p1 + 1, p2 - p1 - 1));
        } catch (...) { continue; }
        s.difficulty = line.substr(p2 + 1);
        scores.push_back(s);
    }
    return scores;
}

void saveScores(const std::vector<Score>& scores) {
    std::ofstream file(SCORES_FILE);
    for (const auto& s : scores) {
        file << s.name << "|" << s.time << "|" << s.difficulty << "\n";
    }
}

void sortScores(std::vector<Score>& scores) {
    for (size_t i{ 0 }; i < scores.size(); ++i) {
        for (size_t j{ 0 }; j < scores.size() - 1 - i; ++j) {
            if (scores[j].time > scores[j + 1].time) {
                std::swap(scores[j], scores[j + 1]);
            }
        }
    }
}

std::string handleCommand(const std::string& cmd) {
    if (cmd.rfind("SAVE:", 0) == 0) {
        auto p1{ cmd.find(':', 5) };
        auto p2{ cmd.find(':', p1 + 1) };
        if (p1 == std::string::npos || p2 == std::string::npos) {
            return "ERROR:Bad format";
        }
        std::string name{ cmd.substr(5, p1 - 5) };
        std::string timeStr{ cmd.substr(p1 + 1, p2 - p1 - 1) };
        std::string diff{ cmd.substr(p2 + 1) };
        int time{ 0 };
        try { time = std::stoi(timeStr); }
        catch (...) { return "ERROR:Bad time"; }
        auto scores{ loadScores() };
        scores.push_back({name, time, diff});
        sortScores(scores);
        if (scores.size() > 10) scores.resize(10);
        saveScores(scores);
        std::cout << "[+] Saved: " << name << " - " << time << "s (" << diff << ")\n";
        return "OK";
    }
    if (cmd == "GET_TOP") {
        auto scores{ loadScores() };
        std::string response;
        for (size_t i{ 0 }; i < scores.size() && i < 10; ++i) {
            response += std::to_string(i + 1) + "." + scores[i].name + ":" + std::to_string(scores[i].time) + ":" + scores[i].difficulty + "\n";
        }
        if (response.empty()) response = "EMPTY\n";
        return response;
    }
    return "ERROR:Unknown command";
}

int main() {
    sf::TcpListener listener;
    if (listener.listen(PORT) != sf::Socket::Status::Done) {
        std::cerr << "Failed to listen on port " << PORT << "\n";
        return 1;
    }

    std::cout << "=== LEADERBOARD SERVER ===\n";
    std::cout << "Listening on port " << PORT << "\n";
    std::cout << "Waiting for clients...\n\n";

    while (true) {
        std::cout << "[DEBUG] Server waiting for accept...\n";
        sf::TcpSocket client;
        if (listener.accept(client) != sf::Socket::Status::Done) {
            std::cerr << "Accept failed\n";
            continue;
        }
        std::cout << "[+] Client connected\n";
        sf::Packet packet;
        std::cout << "[DEBUG] Server waiting for receive...\n";
        if (client.receive(packet) == sf::Socket::Status::Done) {
            std::string cmd;
            packet >> cmd;
            std::cout << "[<] " << cmd << "\n";
            std::string response = handleCommand(cmd);
            sf::Packet out;
            out << response;
            std::cout << "[DEBUG] Server sending response: " << response << "\n";
            if (client.send(out) != sf::Socket::Status::Done) {
                std::cerr << "Send failed\n";
            } else {
                std::cout << "[DEBUG] Server send OK\n";
            }
        } else {
            std::cout << "[DEBUG] Server receive failed\n";
        }

        client.disconnect();
        std::cout << "[-] Client disconnected\n\n";
    }

    return 0;
}