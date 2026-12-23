#include <cstdio>
#include <vector>
// The lift from the lesson: floors 1..5, up or down with equal chance, forced moves at the ends.
int main() {
    std::vector<double> now{1, 0, 0, 0, 0};
    std::printf("| Steps | Floor 1 | Floor 2 | Floor 3 | Floor 4 | Floor 5 |\n|---:|---:|---:|---:|---:|---:|\n");
    for (int k = 0; k <= 5; ++k) {
        std::printf("| %d |", k);
        for (double v : now) std::printf(" %g |", v);
        std::printf("\n");
        std::vector<double> next(5, 0);
        for (int f = 0; f < 5; ++f) {
            if (f == 0) next[1] += now[f];
            else if (f == 4) next[3] += now[f];
            else {
                next[f - 1] += now[f] / 2;
                next[f + 1] += now[f] / 2;
            }
        }
        now = next;
    }
}
