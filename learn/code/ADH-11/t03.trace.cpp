#include <cstdio>
#include "rounds.hpp"
// Five boxes in one cycle.
int main() {
    std::vector<int> goal{1, 2, 3, 4, 0};
    auto rounds = twoRounds(goal);
    std::vector<int> box = goal;
    auto show = [&](const char* when, const char* swaps) {
        std::printf("| %s | %s | ", when, swaps);
        for (int i = 0; i < 5; ++i) std::printf("%d%s", box[i] + 1, i == 4 ? " |\n" : " ");
    };
    std::printf("| Moment | Places swapped | Box home numbers in places 1..5 |\n|---|---|---|\n");
    show("start", "-");
    int r = 0;
    for (const Round& round : rounds) {
        char text[100];
        int len = 0;
        for (auto [a, b] : round) {
            std::swap(box[a], box[b]);
            len += std::snprintf(text + len, sizeof text - len, "%s(%d,%d)", len ? " " : "", a + 1, b + 1);
        }
        show(++r == 1 ? "after round 1" : "after round 2", text);
    }
}
