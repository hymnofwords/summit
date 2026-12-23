#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// Count every pointer step of the sweep on random arrays. Each pointer moves right only, so each makes at most n steps.
int main() {
    mt19937_64 rng(31337);
    int cases = 4000;
    long long sumLeft = 0, sumRight = 0, sumN = 0, worstLeftOverN = 0;
    for (int t = 0; t < cases; ++t) {
        int n = 1 + rng() % 200;
        vector<ll> a(n);
        int mode = rng() % 3;
        for (ll& v : a) v = mode == 0 ? rng() % 3 : mode == 1 ? rng() % 50 : rng() % 1000;
        ll S = rng() % (mode == 2 ? 3000 : 120);
        ll sum = 0;
        int l = 0;
        long long left = 0, right = 0;
        for (int r = 0; r < n; ++r) {
            sum += a[r]; ++right;
            while (sum > S) { sum -= a[l++]; ++left; }
        }
        assert(right == n && left <= n);
        worstLeftOverN = max(worstLeftOverN, left * 100 / n);
        sumLeft += left; sumRight += right; sumN += n;
    }
    printf("%d random arrays, total length %lld\n", cases, sumN);
    printf("right pointer steps: %lld (exactly n for every array)\n", sumRight);
    printf("left pointer steps:  %lld (never more than n; at most %lld%% of n in one array)\n", sumLeft, worstLeftOverN);
    printf("steps in total: %lld, which is %.2f per element (the bound is 2)\n", sumLeft + sumRight, (sumLeft + sumRight) / (double)sumN);
}
