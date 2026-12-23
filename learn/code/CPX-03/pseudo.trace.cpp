#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Numbers 3, 1, 1, 2, 2; total 9, so reach for at most 4.\n\n| after item | sums reachable (0..4) |\n|:---:|:---|\n");
    bool can[5] = {true};
    for (int x : {3, 1, 1, 2, 2}) {
        for (int s = 4; s >= x; --s) if (can[s - x]) can[s] = true;
        printf("| %d |", x);
        for (int s = 0; s <= 4; ++s) if (can[s]) printf(" %d", s);
        printf(" |\n");
    }
}
