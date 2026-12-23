// LNG-05 inputs for museum
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto up = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    int n = up(12); long long in = 0;
    cout << n << "\n";
    for (int i = 0; i < n; i++) {
        long long hi = rng() % 2 ? 9 : 1'000'000'000, c = up(hi);
        if (rng() % 2 && in > 0) c = -up(min(in, hi));
        in += c; cout << c << " \n"[i == n - 1];
    }
}
