#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = 1 + rng() % 7;
    cout << n << '\n';
    for (int i = 0; i < n; ++i) cout << 1 + rng() % 9 << ' ' << rng() % 12 << '\n';
}
