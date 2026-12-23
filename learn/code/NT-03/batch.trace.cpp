#include <bits/stdc++.h>
using namespace std;
// Inverses of 2, 3, 4, 5 modulo 13 with a single power.
int pw(int b, int e, int m) { int r = 1; for (; e; e >>= 1, b = b * b % m) if (e & 1) r = r * b % m; return r; }
int main() {
    const int p = 13;
    vector<int> v = {2, 3, 4, 5}, prefix = {1};
    for (int x : v) prefix.push_back(prefix.back() * x % p);
    printf("prefix products: 1, 2, 6, 24 mod 13 = 11, 120 mod 13 = 3 -> ");
    for (int x : prefix) printf("%d ", x);
    int invAll = pw(prefix.back(), p - 2, p);
    printf("\n\nthe only power: inverse of %d is %d\n\n", prefix.back(), invAll);
    printf("| i | number | inverse = invAll * prefix[i] | invAll after peeling the number off |\n|---:|---:|---:|---:|\n");
    for (int i = 3; i >= 0; --i) {
        int inv = invAll * prefix[i] % p;
        invAll = invAll * v[i] % p;
        printf("| %d | %d | %d (check: %d * %d = %d = 1 mod 13) | %d |\n", i, v[i], inv, v[i], inv, v[i] * inv, invAll);
    }
}
