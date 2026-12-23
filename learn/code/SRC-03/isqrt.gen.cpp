#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int t = 1 + rng() % 20;
    cout << t << "\n";
    for (int i = 0; i < t; i++) {
        long long N;
        int r = rng() % 4;
        if (r == 0) N = rng() % 50;
        else if (r == 1) N = (long long)(rng() % 1000000000000000001ULL);
        else { long long x = rng() % 1000000001; N = x * x + (r == 2 ? 0 : -1); if (N < 0) N = 0; if (N > 1000000000000000000LL) N = 1000000000000000000LL; }
        cout << N << "\n";
    }
}
