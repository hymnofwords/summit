#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;
// How many calls does a search make with and without pruning? Two searches from the article, same inputs, counted by the program.
ull adj[40];
ll calls;
int best;
void plain(ull cand, int size) {                         // no bound: every clique is visited
    ++calls; best = max(best, size);
    while (cand) { int v = __builtin_ctzll(cand); cand &= cand - 1; plain(cand & adj[v], size + 1); }
}
void bounded(ull cand, int size) {                       // the bound size + |cand| <= best
    ++calls; best = max(best, size);
    while (cand) {
        if (size + __builtin_popcountll(cand) <= best) return;
        int v = __builtin_ctzll(cand); cand &= cand - 1; bounded(cand & adj[v], size + 1);
    }
}
int M;
ll callsA, callsB, callsC;
ll sumPlain(int next, int left, int need) { ++callsA; if (!left) return need == 0; ll t = 0; for (int x = next; x <= M; ++x) t += sumPlain(x + 1, left - 1, need - x); return t; }
ll sumRange(int next, int left, int need) { ++callsB; if (!left) return need == 0; ll t = 0; for (int x = next; x <= M - left + 1; ++x) t += sumRange(x + 1, left - 1, need - x); return t; }
ll sumBounds(int next, int left, int need) {
    ++callsC;
    if (!left) return need == 0;
    int lo = left * next + left * (left - 1) / 2, hi = left * M - left * (left - 1) / 2;
    if (need < lo || need > hi) return 0;
    ll t = 0; for (int x = next; x <= M - left + 1; ++x) t += sumBounds(x + 1, left - 1, need - x); return t;
}
int main() {
    printf("**Largest group of mutual friends**, random graphs, each pair of people are friends with probability three quarters.\n\n");
    printf("| people | largest group | calls without the bound | calls with the bound |\n|---:|---:|---:|---:|\n");
    mt19937_64 rng(2027);
    for (int n : {20, 24, 28, 32}) {
        for (int i = 0; i < n; ++i) adj[i] = 0;
        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) if (rng() % 4 != 0) { adj[i] |= 1ULL << j; adj[j] |= 1ULL << i; }
        ull all = (1ULL << n) - 1;
        calls = 0; best = 0; plain(all, 0); ll c1 = calls; int ans = best;
        calls = 0; best = 0; bounded(all, 0); ll c2 = calls;
        printf("| %d | %d | %lld | %lld |\n", n, ans, c1, c2);
    }
    printf("\n**Sets of k distinct numbers from 1..M with a given sum**, M = 30, k = 8.\n\n");
    printf("| sum | sets | calls, plain loops | calls, loops stop at the last useful number | calls, also cut by the sum bounds |\n|---:|---:|---:|---:|---:|\n");
    M = 30;
    for (int S : {36, 80, 120, 200}) {
        callsA = callsB = callsC = 0;
        ll a = sumPlain(1, 8, S), b = sumRange(1, 8, S), c = sumBounds(1, 8, S);
        printf("| %d | %lld | %lld | %lld | %lld |\n", S, a, callsA, callsB, callsC);
        if (a != b || b != c) printf("MISMATCH\n");
    }
}
