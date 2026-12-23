#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int t = 1 + rng() % 20;
    cout << t << "\n";
    for (int i = 0; i < t; i++) {
        long long N;
        int r = rng() % 3;
        if (r == 0) N = 1 + rng() % 60;
        else if (r == 1) N = 1 + (long long)(rng() % 1000000000000000000ULL);
        else { long long k = 1 + rng() % 1414213562; N = k * (k + 1) / 2 + (long long)(rng() % 3) - 1; if (N < 1) N = 1; if (N > 1000000000000000000LL) N = 1000000000000000000LL; }
        cout << N << "\n";
    }
}
