#include <bits/stdc++.h>
using namespace std;
// Rod cutting: number of ways to cut, calls of the try-everything recursion, and steps of the table.
long long calls = 0;
vector<long long> p;
long long go(int left) {
    ++calls;
    long long best = 0;
    for (int first = 1; first <= left; ++first) best = max(best, p[first] + go(left - first));
    return best;
}
int main() {
    mt19937_64 rng(2);
    printf("| rod length n | different ways to cut, 2^(n-1) | calls of the try-everything recursion | table steps n(n+1)/2 |\n|---:|---:|---:|---:|\n");
    for (int n : {4, 8, 12, 16, 20}) {
        p.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) p[i] = 1 + (long long)(rng() % 30);
        calls = 0;
        go(n);
        printf("| %d | %lld | %lld | %d |\n", n, 1LL << (n - 1), calls, n * (n + 1) / 2);
    }
}
