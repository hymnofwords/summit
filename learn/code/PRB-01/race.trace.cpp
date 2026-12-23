#include <bits/stdc++.h>
using namespace std;
int main() {
    double E[20] = {};
    printf("Reach 6 with a die of faces 1..3: filled from the end.\n\n| total s | next totals | E[s] = 1 + their average |\n|:---:|:---:|:---:|\n");
    for (int s = 5; s >= 0; --s) {
        double sum = 0; for (int f = 1; f <= 3; ++f) sum += E[s + f];
        E[s] = 1 + sum / 3;
        printf("| %d | %d, %d, %d | %.4f |\n", s, s + 1, s + 2, s + 3, E[s]);
    }
}
