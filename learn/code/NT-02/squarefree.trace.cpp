#include <bits/stdc++.h>
using namespace std;
// Square-free parts of 18 8 50 3 27 12 and the pairs they give.
int main() {
    vector<int> a = {18, 8, 50, 3, 27, 12};
    map<int, int> cnt;
    printf("| a | factorisation | primes with an odd exponent | square-free part |\n|---:|---|---|---:|\n");
    for (int x : a) {
        int y = x, part = 1;
        string fac, odd;
        for (int p = 2; p <= y; ++p) {
            int e = 0;
            while (y % p == 0) y /= p, ++e;
            if (!e) continue;
            fac += (fac.empty() ? "" : " * ") + to_string(p) + "^" + to_string(e);
            if (e % 2) { part *= p; odd += (odd.empty() ? "" : ", ") + to_string(p); }
        }
        ++cnt[part];
        printf("| %d | %s | %s | %d |\n", x, fac.c_str(), odd.empty() ? "none" : odd.c_str(), part);
    }
    long long pairs = 0;
    printf("\n| square-free part | how many numbers | pairs |\n|---:|---:|---:|\n");
    for (auto [part, c] : cnt) { printf("| %d | %d | %d |\n", part, c, c * (c - 1) / 2); pairs += c * (c - 1) / 2; }
    printf("\nPairs with a square product: %lld.\n", pairs);
}
