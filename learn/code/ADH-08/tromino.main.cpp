#include <iostream>
#include "tromino.hpp"
int main() {
    int n, r, c;
    std::cin >> n >> r >> c;
    std::vector<Piece> out;
    if (!cover(n, r, c, out)) { std::cout << "NO\n"; return 0; }
    std::vector<int> used(n * n, 0);
    used[r * n + c] = 1;
    bool good = true;
    for (auto p : out)
        for (int k = 0; k < 3; ++k) {
            int a = p.r + (p.across ? 0 : k), b = p.c + (p.across ? k : 0);
            if (a < 0 || a >= n || b < 0 || b >= n) { good = false; continue; }
            good &= ++used[a * n + b] == 1;
        }
    for (int u : used) good &= u == 1;
    std::cout << (good ? "YES" : "BROKEN") << '\n';
}
