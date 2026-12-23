#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = rng() % 7 + 1; long long hi = rng() % 2 ? 10 : 1'000'000'000;
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << (long long)(rng() % (2 * hi + 1)) - hi << (i + 1 < n ? " " : "\n");
}
