// Example problem E1: count the closed paddocks made by level and upright fences.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

// [region solve]
struct Fence {
    long long x1, y1, x2, y2;  // x1 <= x2 and y1 <= y2
};

// Fences of the same direction never touch. Usage: paddocks(level, upright)
long long paddocks(const std::vector<Fence>& level, const std::vector<Fence>& upright) {
    int h = int(level.size()), s = h + int(upright.size());
    std::vector<int> boss(s);
    std::iota(boss.begin(), boss.end(), 0);
    auto find = [&](int v) {
        while (boss[v] != v) v = boss[v] = boss[boss[v]];
        return v;
    };
    long long meetings = 0;
    int pieces = s;
    for (int i = 0; i < h; ++i)
        for (int j = h; j < s; ++j) {
            const Fence &a = level[i], &b = upright[j - h];
            if (b.x1 < a.x1 || b.x1 > a.x2 || a.y1 < b.y1 || a.y1 > b.y2) continue;
            ++meetings;  // a crossing, a T or a corner: they all count
            int u = find(i), v = find(j);
            if (u != v) boss[u] = v, --pieces;
        }
    return meetings - s + pieces;
}
// [endregion]

int main() {
    int s = 0;
    std::cin >> s;
    std::vector<Fence> level, upright;
    for (int i = 0; i < s; ++i) {
        Fence f{};
        std::cin >> f.x1 >> f.y1 >> f.x2 >> f.y2;
        if (f.x1 > f.x2) std::swap(f.x1, f.x2);
        if (f.y1 > f.y2) std::swap(f.y1, f.y2);
        (f.y1 == f.y2 ? level : upright).push_back(f);
    }
    std::cout << paddocks(level, upright) << '\n';
}
