// Regions inside the circle when every pair of n points on it is joined.
// The points are given in order round a convex curve, with small integer coordinates.
#include <array>
#include <iostream>
#include <map>
#include <numeric>
#include <set>
#include <vector>

int main() {
    int n = 0;
    std::cin >> n;
    std::vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) std::cin >> x[i] >> y[i];
    // [region count]
    std::map<std::array<long long, 3>, std::set<int>> meeting;  // exact crossing point -> chords through it
    std::vector<std::pair<int, int>> chord;
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b) chord.push_back({a, b});
    for (int i = 0; i < int(chord.size()); ++i)
        for (int j = i + 1; j < int(chord.size()); ++j) {
            auto [a, b] = chord[i];
            auto [c, d] = chord[j];
            if (!(a < c && c < b && b < d)) continue;  // round a circle, only alternating ends cross
            long long rx = x[b] - x[a], ry = y[b] - y[a], sx = x[d] - x[c], sy = y[d] - y[c];
            long long bottom = rx * sy - ry * sx, t = (x[c] - x[a]) * sy - (y[c] - y[a]) * sx;
            std::array<long long, 3> at{x[a] * bottom + rx * t, y[a] * bottom + ry * t, bottom};
            long long g = std::gcd(std::gcd(at[0], at[1]), at[2]);
            if (at[2] < 0) g = -g;
            for (long long& value : at) value /= g;
            meeting[at].insert(i);
            meeting[at].insert(j);
        }
    long long regions = 1 + (long long)chord.size();
    for (const auto& [at, through] : meeting) regions += (long long)through.size() - 1;
    std::cout << regions << '\n';
    // [endregion]
}
