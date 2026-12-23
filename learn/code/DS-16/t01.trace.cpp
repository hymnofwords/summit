#include <algorithm>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>
struct Q { int l, r, t, id; };
int main() {
    std::vector<int> a{1, 2, 1, 3, 2, 1};
    std::vector<std::pair<int, int>> ch{{1, 1}, {4, 3}, {0, 2}};
    std::vector<Q> qs{{0, 3, 0, 0}, {2, 5, 2, 1}, {0, 3, 3, 2}, {1, 4, 1, 3}};
    const int B = 3;
    std::sort(qs.begin(), qs.end(), [](const Q& x, const Q& y) {
        if (x.l / B != y.l / B) return x.l / B < y.l / B;
        if (x.r / B != y.r / B) return x.r / B < y.r / B;
        return x.t < y.t;
    });
    std::printf("| Query | Blocks of l, r | Changes wanted | Window after the moves | Values inside | Kinds | Frame moves | Time moves |\n|---|---|---:|---|---|---:|---:|---:|\n");
    int l = 0, r = -1, t = 0, frame = 0, time = 0;
    for (const Q& q : qs) {
        int f0 = frame, t0 = time;
        auto flip = [&](int i) { std::swap(a[ch[i].first], ch[i].second); ++time; };
        while (t < q.t) flip(t++);
        while (t > q.t) flip(--t);
        while (l > q.l) --l, ++frame;
        while (r < q.r) ++r, ++frame;
        while (l < q.l) ++l, ++frame;
        while (r > q.r) --r, ++frame;
        std::string inside;
        std::vector<int> seen;
        for (int i = l; i <= r; ++i) {
            inside += std::to_string(a[i]) + (i < r ? " " : "");
            if (std::find(seen.begin(), seen.end(), a[i]) == seen.end()) seen.push_back(a[i]);
        }
        std::printf("| #%d (l=%d, r=%d) | %d, %d | %d | [%d, %d] | %s | %zu | %d | %d |\n", q.id + 1, q.l, q.r, q.l / B, q.r / B,
                    q.t, l, r, inside.c_str(), seen.size(), frame - f0, time - t0);
    }
    std::printf("\nTotal: %d frame moves and %d time moves.\n", frame, time);
}
