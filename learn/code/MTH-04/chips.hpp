#pragma once
#include <map>

struct Result {
    long long moves, left, right, squares;
};
// [region fire]
// A cell with two or more chips sends one chip left and one right. Start: k chips on cell 0.
inline Result fire(int k) {
    std::map<int, int> chips{{0, k}};
    long long moves = 0;
    bool moved = true;
    while (moved) {
        moved = false;
        for (auto [cell, count] : std::map<int, int>(chips)) {  // walk a copy
            if (chips[cell] < 2) continue;
            chips[cell] -= 2;
            ++chips[cell - 1];
            ++chips[cell + 1];
            ++moves;
            moved = true;
        }
    }
    Result out{moves, 0, 0, 0};
    for (auto [cell, count] : chips) {
        if (count == 0) continue;
        if (cell < 0) out.left += count;
        if (cell > 0) out.right += count;
        out.squares += static_cast<long long>(cell) * cell * count;
    }
    return out;
}
// The potential argument's prediction for the number of moves.
inline long long predicted_moves(long long k) {
    long long h = k / 2;
    return h * (h + 1) * (2 * h + 1) / 6;
}
// [endregion]
