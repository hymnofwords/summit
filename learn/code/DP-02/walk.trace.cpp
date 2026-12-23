#include <bits/stdc++.h>
using namespace std;
// Corridor 0..4, start on 2, each step right or left with probability 1/2, walls at 0 and 4. Numerators over 2^t.
int main() {
    int L = 4, T = 6;
    vector<long long> mass(L + 1, 0);
    mass[2] = 1;
    printf("Corridor of squares 0 to 4, walker starts on square 2, each step goes right or left with probability 1/2. Squares 0 and 4 are walls. The table shows the probability of each square times 2^t after t steps.\n\n| t | 2^t | square 0 | square 1 | square 2 | square 3 | square 4 |\n|:---:|:---:|:---:|:---:|:---:|:---:|:---:|\n");
    for (int t = 0; t <= T; ++t) {
        printf("| %d | %d |", t, 1 << t);
        for (int x = 0; x <= L; ++x) printf(" %lld |", mass[x]);
        printf("\n");
        vector<long long> next(L + 1, 0);
        next[0] = mass[0] * 2;
        next[L] = mass[L] * 2;
        for (int x = 1; x < L; ++x) next[x - 1] += mass[x], next[x + 1] += mass[x];
        mass.swap(next);
    }
    printf("\nA wall keeps its mass, so its numerator doubles when the denominator doubles. After 6 steps the walker is on square 4 with probability 28/64, on square 0 with probability 28/64 and still in the middle (square 2) with probability 8/64.\n");
}
