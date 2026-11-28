#ifndef MINESWEEPER_DIFFICULTY_H
#define MINESWEEPER_DIFFICULTY_H

#include <array>

struct Difficulty {
    int rows{};
    int cols{};
    int mines{};
};

namespace Difficulties {
    inline constexpr Difficulty Beginner{ 9, 9, 10 };
    inline constexpr Difficulty Intermediate{ 16, 16, 40 };
    inline constexpr Difficulty Expert{ 16, 30, 99 };

    enum Type {
        beginner,
        intermediate,
        expert,
    };
    constexpr std::array types{ beginner, intermediate, expert };
    constexpr std::array levels{ L"Новичок", L"Любитель", L"Профессионал" };
    constexpr std::array descriptions{ L"Поле 9x9, 10 мин", L"Поле 16x16, 40 мин", L"Поле 30x16, 99 мин" };
}

inline constexpr auto DIFFICULTY_FILE{ "difficulty.txt" };

#endif //MINESWEEPER_DIFFICULTY_H
