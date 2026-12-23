#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int t = rng() % 6 + 1; cout << t << "\n";
    while (t--) {
        long long r = rng() % (rng() % 2 ? 100 : 1'000'000'000) + 1, x = r * r;
        int kind = rng() % 3;
        cout << (kind == 0 ? x - 1 : kind == 1 ? x : (long long)(rng() % 1'000'000'000'000'000'000) + 1) << "\n";
    }
}
