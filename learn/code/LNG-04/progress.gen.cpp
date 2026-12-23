#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int t = rng() % 6 + 1; cout << t << "\n";
    while (t--) {
        long long hi = 1; for (int k = rng() % 17; k > 0; k--) hi *= 10;
        long long n = rng() % hi + 1, d = rng() % 5 == 0 ? n - (n > 1) : (long long)(rng() % (n + 1));
        cout << d << " " << n << "\n";
    }
}
