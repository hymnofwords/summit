#include <bits/stdc++.h>
using namespace std;
int main() {
    const long long M = 1000000007;
    auto pw = [&](long long b, long long e) { long long r = 1; while (e) { if (e & 1) r = r * b % M; b = b * b % M; e >>= 1; } return r; };
    printf("Fractions as residues modulo 1,000,000,007.\n\n| fraction | inverse of the denominator | residue |\n|:---:|:---:|:---:|\n");
    int f[5][2] = {{1, 2}, {1, 3}, {2, 3}, {3, 8}, {5, 6}};
    for (auto& x : f) { long long i = pw(x[1], M - 2); printf("| %d/%d | %lld | %lld |\n", x[0], x[1], i, x[0] * i % M); }
}
