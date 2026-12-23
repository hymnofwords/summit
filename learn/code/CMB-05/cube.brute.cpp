#include <algorithm>
#include <array>
#include <iostream>
#include <set>
// Faces as direction vectors; rotations are all signed axis swaps with determinant +1.
int main() {
    int k;
    std::cin >> k;
    const std::array<std::array<int, 3>, 6> face{{{0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}, {-1, 0, 0}, {1, 0, 0}}};
    std::set<std::array<int, 6>> orbits;
    int total = 1;
    for (int i = 0; i < 6; ++i) total *= k;
    for (int code = 0; code < total; ++code) {
        std::array<int, 6> colour{}, best{};
        best.fill(1000);
        for (int i = 0, c = code; i < 6; ++i, c /= k) colour[i] = c % k;
        std::array<int, 3> axis{0, 1, 2};
        do {
            int inversions = (axis[0] > axis[1]) + (axis[0] > axis[2]) + (axis[1] > axis[2]);
            for (int signs = 0; signs < 8; ++signs) {
                int det = (inversions % 2) ? -1 : 1;
                for (int d = 0; d < 3; ++d)
                    if ((signs >> d) & 1) det = -det;
                if (det != 1) continue;
                std::array<int, 6> turned{};
                for (int f = 0; f < 6; ++f) {
                    std::array<int, 3> v{};
                    for (int d = 0; d < 3; ++d) v[d] = face[f][axis[d]] * (((signs >> d) & 1) ? -1 : 1);
                    for (int g = 0; g < 6; ++g)
                        if (face[g] == v) turned[g] = colour[f];
                }
                best = std::min(best, turned);
            }
        } while (std::next_permutation(axis.begin(), axis.end()));
        orbits.insert(best);
    }
    std::cout << orbits.size() << '\n';
}
