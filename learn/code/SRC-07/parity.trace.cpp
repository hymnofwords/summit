#include <bits/stdc++.h>
using namespace std;
// Can a walk of exactly L moves reach T from here? Distance and parity say.
int main() {
    printf("target T at row 2, column 3; a walk of L = 7 moves starts at row 0, column 0\n\n");
    printf("| after | standing on | moves left | distance to T | enough moves? | verdict |\n|---:|:---:|---:|---:|:---:|---|\n");
    struct P { int r, c, steps; };
    vector<P> ps = {{0, 0, 0}, {0, 1, 1}, {1, 1, 2}, {0, 2, 2}, {2, 0, 2}, {0, 4, 4}, {4, 0, 4}, {1, 3, 6}, {2, 3, 7}};
    for (auto p : ps) {
        int left = 7 - p.steps, dist = abs(p.r - 2) + abs(p.c - 3);
        printf("| %d | (%d,%d) | %d | %d | %s | %s |\n", p.steps, p.r, p.c, left, dist, dist <= left ? "yes" : "no", dist <= left ? "keep going" : "cut");
    }
    int dist = 5;
    printf("\nParity. From the start the distance is %d. With L = 7 the difference 7 - %d = %d is even: a walk may exist. With L = 6 the difference is %d, which is odd, so no walk of exactly 6 moves can end on T, and the search can stop before the first move.\n", dist, dist, 7 - dist, 6 - dist);
}
