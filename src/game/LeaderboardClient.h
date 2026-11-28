#ifndef MINESWEEPER_LEADERBOARDCLIENT_H
#define MINESWEEPER_LEADERBOARDCLIENT_H

#include <SFML/Network.hpp>
#include <string>
#include <vector>

struct ScoreEntry {
    std::string name;
    int time;
    std::string difficulty;
};

class LeaderboardClient {
public:
    LeaderboardClient(const std::string& ip = "127.0.0.1", unsigned short port = 54000);

    bool submitScore(const std::string& name, int timeSeconds, const std::string& difficulty);
    std::vector<ScoreEntry> getTopScores();

private:
    sf::TcpSocket socket_;
    bool connected_{ false };
    std::string host_;
    unsigned short port_;
    void connectToServer();
};

#endif