// Last coat of paint, teaching version: process the coats backwards and give every cell its colour once.
// Input: n q, then q coats l r c (cells l..r get colour c, later coats cover earlier ones).
// Output: the final colour of cells 1..n on one line (0 for a cell that was never painted).
#include <iostream>
#include <vector>
// [region solve]
std::vector<int> finalColours(int n, const std::vector<std::vector<int>>& coats) {
    std::vector<int> next(n + 2), colour(n + 1, 0);
    for (int i = 0; i < n + 2; ++i) next[i] = i;            // next[x] = first cell at or after x that is still unpainted
    auto find = [&](int x) {
        while (next[x] != x) {
            next[x] = next[next[x]];
            x = next[x];
        }
        return x;
    };
    for (int i = (int)coats.size() - 1; i >= 0; --i) {      // the last coat decides, so go from the last to the first
        int l = coats[i][0], r = coats[i][1], c = coats[i][2];
        for (int x = find(l); x <= r; x = find(x)) {
            colour[x] = c;
            next[x] = x + 1;                                // this cell is decided; skip it from now on
        }
    }
    return colour;
}
// [endregion]

int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::vector<int>> coats(q, std::vector<int>(3));
    for (auto& c : coats) std::cin >> c[0] >> c[1] >> c[2];
    std::vector<int> colour = finalColours(n, coats);
    for (int x = 1; x <= n; ++x) std::cout << colour[x] << (x < n ? ' ' : '\n');
}
