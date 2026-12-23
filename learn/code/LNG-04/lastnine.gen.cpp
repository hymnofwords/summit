#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = rng() % 12 + 1; long long hi = rng() % 2 ? 1'000'000'000 : 50;
    cout << n << "\n";
    while (n--) cout << rng() % hi + 1 << (n ? " " : "\n");
}
