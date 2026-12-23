// Random input for freq.contest only: values in [-10^6, 10^6], including the extremes.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = 1 + rng() % 40;
    int small = rng() % 2;
    cout << n << "\n";
    for (int i = 0; i < n; i++) {
        int r = rng() % 10;
        int v = r == 0 ? -1'000'000 : r == 1 ? 1'000'000 : small ? (int)(rng() % 9) - 4 : (int)(rng() % 2'000'001) - 1'000'000;
        cout << v << (i + 1 < n ? ' ' : '\n');
    }
}
