#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// The search of the teaching version for growing limits: the winner, its divisor count, and how many search nodes were visited.
static const int P[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
ll bestN, bestD, nodes;
void go(int i, ll n, int maxE, ll d, ll limit) {
    ++nodes;
    if (d > bestD || (d == bestD && n < bestN)) bestD = d, bestN = n;
    if (i == 15) return;
    ll v = n;
    for (int e = 1; e <= maxE && v <= limit / P[i]; ++e) { v *= P[i]; go(i + 1, v, e, d * (e + 1), limit); }
}
int main() {
    printf("| limit N | smallest n <= N with most divisors | d(n) | search nodes visited |\n|---:|---:|---:|---:|\n");
    ll limit = 1;
    for (int k = 1; k <= 18; ++k) {
        limit *= 10;
        if (k % 3 && k != 18) continue;
        bestN = bestD = 1; nodes = 0;
        go(0, 1, 62, 1, limit);
        printf("| 10^%d | %lld | %lld | %lld |\n", k, bestN, bestD, nodes);
    }
}
