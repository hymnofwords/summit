// Random input for freq.*: values in [0, 10^6]; small ranges often, so there are many repeats.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = 1 + rng() % 40;
    int mode = rng() % 4;
    int hi = mode == 0 ? 1'000'000 : mode == 1 ? 3 : mode == 2 ? 12 : 60;
    cout << n << "\n";
    for (int i = 0; i < n; i++) {
        int v = mode == 0 && rng() % 3 == 0 ? 1'000'000 - (int)(rng() % 3) : (int)(rng() % (hi + 1));
        cout << v << (i + 1 < n ? ' ' : '\n');
    }
}
