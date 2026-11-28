#include "LeaderboardClient.h"
#include <iostream>
#include <sstream>

LeaderboardClient::LeaderboardClient(const std::string& ip, unsigned short port)
    : host_{ ip }, port_{ port } {
    connectToServer();
}

void LeaderboardClient::connectToServer() {
    // Сначала гарантированно закрываем старый сокет, чтобы SFML 3 не ругался
    socket_.disconnect();

    sf::IpAddress address{ 127, 0, 0, 1 };
    if (socket_.connect(address, port_, sf::seconds(5.f)) == sf::Socket::Status::Done) {
        connected_ = true;
        std::cout << "[Net] Connected to server\n";
    } else {
        connected_ = false;
        std::cerr << "[Net] Connect failed. Is server running?\n";
    }
}

bool LeaderboardClient::submitScore(const std::string& name, int timeSeconds, const std::string& difficulty) {
    if (!connected_) connectToServer();
    if (!connected_) return false;

    std::string msg{ "SAVE:" + name + ":" + std::to_string(timeSeconds) + ":" + difficulty };
    sf::Packet p;
    p << msg;

    if (socket_.send(p) != sf::Socket::Status::Done) {
        std::cerr << "[Net] Send failed\n";
        connected_ = false;
        return false;
    }

    sf::Packet resp;
    if (socket_.receive(resp) != sf::Socket::Status::Done) {
        std::cerr << "[Net] Receive failed\n";
        connected_ = false;
        return false;
    }

    std::string reply;
    resp >> reply;
    std::cout << "[Net] Server said: " << reply << "\n";

    // Сервер сам разрывает соединение после ответа.
    // Помечаем себя как отключенного, чтобы в следующий раз переподключились.
    connected_ = false;
    return reply.find("OK") != std::string::npos;
}

std::vector<ScoreEntry> LeaderboardClient::getTopScores() {
    std::vector<ScoreEntry> scores;
    if (!connected_) connectToServer();
    if (!connected_) return scores;

    sf::Packet p;
    p << std::string("GET_TOP");
    if (socket_.send(p) != sf::Socket::Status::Done) {
        std::cerr << "[Net] Send failed\n";
        connected_ = false;
        return scores;
    }

    sf::Packet resp;
    if (socket_.receive(resp) != sf::Socket::Status::Done) {
        std::cerr << "[Net] Receive failed\n";
        connected_ = false;
        return scores;
    }

    std::string data;
    resp >> data;

    std::istringstream stream{ data };
    std::string line;
    while (std::getline(stream, line)) {
        if (line.empty()) continue;
        auto dot{ line.find('.') };
        auto c1{ line.find(':', dot) };
        auto c2{ line.find(':', c1 + 1) };
        if (dot == std::string::npos || c1 == std::string::npos || c2 == std::string::npos) continue;

        ScoreEntry s;
        s.name = line.substr(dot + 1, c1 - dot - 1);
        try { s.time = std::stoi(line.substr(c1 + 1, c2 - c1 - 1)); }
        catch (...) { continue; }
        s.difficulty = line.substr(c2 + 1);
        scores.push_back(s);
    }

    // Сервер разрывает соединение после ответа
    connected_ = false;
    return scores;
}