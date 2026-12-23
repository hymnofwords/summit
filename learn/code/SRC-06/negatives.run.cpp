#include <bits/stdc++.h>
using namespace std;
// The "shrink while enough" sweep for the shortest segment with sum >= S, tried on arrays that may hold negative numbers.
int sweep(const vector<int>& a, int S) {
    int n = (int)a.size(), best = n + 1, l = 0, sum = 0;
    for (int r = 0; r < n; ++r) {
        sum += a[r];
        while (l <= r && sum >= S) { best = min(best, r - l + 1); sum -= a[l++]; }
    }
    return best;
}
int brute(const vector<int>& a, int S) {
    int n = (int)a.size(), best = n + 1;
    for (int l = 0; l < n; ++l) { int s = 0; for (int r = l; r < n; ++r) { s += a[r]; if (s >= S) { best = min(best, r - l + 1); break; } } }
    return best;
}
int main() {
    mt19937_64 rng(99);
    for (int lowest : {0, -1, -3}) {
        int cases = 20000, wrong = 0;
        for (int t = 0; t < cases; ++t) {
            int n = 1 + rng() % 10;
            vector<int> a(n);
            for (int& v : a) v = lowest + (int)(rng() % (6 - lowest));   // values from `lowest` up to 5
            int S = 1 + rng() % 12;
            wrong += sweep(a, S) != brute(a, S);
        }
        printf("smallest allowed value %2d: the sweep is wrong in %d of %d random arrays (%.1f%%)\n", lowest, wrong, cases, 100.0 * wrong / cases);
    }
}
