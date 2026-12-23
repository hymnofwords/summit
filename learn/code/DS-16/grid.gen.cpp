#include <iostream>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int big = r.get(0, 19) == 0;
    int R = r.get(1, 7), C = big ? r.get(60, 140) : r.get(1, 7), h = r.get(1, 3), w = r.get(1, 3), dense = r.get(1, 9);
    std::cout << R << ' ' << C << ' ' << h << ' ' << w << '\n';
    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) std::cout << (r.get(1, 10) <= dense ? '#' : '.');
        std::cout << '\n';
    }
    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) std::cout << "#.?"[r.get(0, 2)];
        std::cout << '\n';
    }
}
