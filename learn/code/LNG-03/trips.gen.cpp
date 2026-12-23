#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = int(rng() % 9);                       // sometimes no trip at all
    unsigned big = rng() % 4 == 0 ? 1000000000u : 50u;
    for (int i = 0; i < n; i++) {
        cout << 1 + rng() % big;
        if (i + 1 < n) cout << (rng() % 3 == 0 ? "\n" : " ");
    }
    if (n && rng() % 2) cout << "\n";             // sometimes no line end after the last number
}
