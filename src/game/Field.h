#ifndef MINESWEEPER_FIELD_H
#define MINESWEEPER_FIELD_H

#include <vector>
#include "Cell.h"
#include "Difficulty.h"

class Field {
public:
    enum State {
        ready,
        won,
        lost,
        playing,
    };

    Field(int rows, int cols, int mines);
    explicit Field(Difficulty d);
    void restart();
    void reveal(int row, int col);
    void flag(int row, int col);
    State state() const;

    int rows() const;
    int cols() const;
    const Cell& at(int row, int col) const;
    bool isExploded(int row, int col) const;

private:
    Cell& cell(int row, int col);
    void placeMines(int row, int col);
    void isWin();
    void lose();
    std::vector<std::pair<int, int>> getNeighbours(int row, int col);
    void cascadeReveal(int row, int col);
    void chord(int row, int col);

    std::vector<Cell> cells_{};
    int rows_{ 0 };
    int cols_{ 0 };
    int mines_{ 0 };
    int marked_{ 0 };
    State state_{ ready };
    int explodeRow_{ -1 };
    int explodeCol_{ -1 };

    friend class GameWindow;
};

#endif //MINESWEEPER_FIELD_H
