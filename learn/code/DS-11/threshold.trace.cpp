#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Colours 1 2 3 1 1 1 2 at positions 0 to 6. Colour 1 occurs 4 times, so it is heavy when the limit is 3.\n\n| position | colour | nearest colour 1 (distance) |\n|:---:|:---:|:---:|\n");
    int a[7] = {1, 2, 3, 1, 1, 1, 2};
    for (int i = 0; i < 7; ++i) { int best = 100; for (int j = 0; j < 7; ++j) if (a[j] == 1) best = min(best, abs(i - j)); printf("| %d | %d | %d |\n", i, a[i], best); }
    printf("\nBest distance from colour 1 to colour 2 is 1, to colour 3 is 1.\n");
}
