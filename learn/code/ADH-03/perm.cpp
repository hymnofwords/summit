// ADH-03.05: building permutations of 1..n with a required property.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region rotate]
// Move everything r places to the left, wrapping round: p[i] = ((i + r) mod n) + 1 for position i = 0 .. n-1.
// If r is not a multiple of n, no number stays where it started.
vector<int> rotateLeft(int n, int r) {
    vector<int> p(n);
    for (int i = 0; i < n; ++i) p[i] = (int)((i + (ll)r) % n) + 1;
    return p;
}
int cycleCount(const vector<int>& p) {            // cycles of the map i -> p[i]
    int n = p.size(), cycles = 0;
    vector<char> seen(n, 0);
    for (int i = 0; i < n; ++i) {
        if (seen[i]) continue;
        ++cycles;
        for (int j = i; !seen[j]; j = p[j] - 1) seen[j] = 1;
    }
    return cycles;
}
// [endregion]

// [region k-ascents]
// An ascent is a place where p[i] < p[i+1]. The smallest permutation (as a list) with exactly k ascents, 0 <= k <= n-1:
// count up 1, 2, ..., k, then drop to n and count down n, n-1, ..., k+1. The only ascent after the climb is k -> n.
vector<int> smallestWithAscents(int n, int k) {
    vector<int> p;
    for (int v = 1; v <= k; ++v) p.push_back(v);
    for (int v = n; v > k; --v) p.push_back(v);
    return p;
}
int ascents(const vector<int>& p) {
    int a = 0;
    for (size_t i = 0; i + 1 < p.size(); ++i) a += p[i] < p[i + 1];
    return a;
}
// [endregion]

// [region few-swaps]
// The smallest list reachable from p by at most k swaps of neighbouring entries.
// For each position in turn, bring the smallest entry within reach to the front, paying one swap per place it travels.
vector<int> smallestWithSwaps(vector<int> p, ll k) {
    int n = p.size();
    for (int i = 0; i < n && k > 0; ++i) {
        int far = (int)min<ll>(n - 1, i + k), best = i;
        for (int j = i + 1; j <= far; ++j)
            if (p[j] < p[best]) best = j;
        for (int j = best; j > i; --j) swap(p[j], p[j - 1]);
        k -= best - i;
    }
    return p;
}
// [endregion]

static vector<int> smallestWithSwapsBySearch(const vector<int>& start, int k) {      // breadth-first, every list within k swaps
    set<vector<int>> seen = {start};
    vector<vector<int>> frontier = {start};
    for (int step = 0; step < k; ++step) {
        vector<vector<int>> next;
        for (auto& q : frontier)
            for (size_t i = 0; i + 1 < q.size(); ++i) {
                auto r = q;
                swap(r[i], r[i + 1]);
                if (seen.insert(r).second) next.push_back(r);
            }
        frontier = next;
    }
    return *seen.begin();
}

static string show(const vector<int>& p) { string s; for (int v : p) s += to_string(v) + " "; return s; }

int main() {
    cout << "| n | shift r | rotated | fixed points | cycles | gcd(n, r) |\n|---:|---:|---|---:|---:|---:|\n";
    for (auto nr : vector<pair<int, int>>{{6, 1}, {6, 2}, {6, 3}, {7, 3}, {8, 4}}) {
        auto p = rotateLeft(nr.first, nr.second);
        int fixed = 0;
        for (int i = 0; i < nr.first; ++i) fixed += p[i] == i + 1;
        cout << "| " << nr.first << " | " << nr.second << " | " << show(p) << "| " << fixed << " | " << cycleCount(p) << " | " << std::gcd(nr.first, nr.second) << " |\n";
        assert(fixed == 0 && cycleCount(p) == std::gcd(nr.first, nr.second));
    }
    cout << "\n| n = 6, k ascents | smallest permutation |\n|---:|---|\n";
    for (int k = 0; k <= 5; ++k) {
        auto p = smallestWithAscents(6, k);
        cout << "| " << k << " | " << show(p) << "|\n";
        assert(ascents(p) == k);
    }
    cout << "\nAt most 3 neighbour swaps on 5 3 4 1 2: " << show(smallestWithSwaps({5, 3, 4, 1, 2}, 3)) << "\n\n";
    assert((smallestWithSwaps({5, 3, 4, 1, 2}, 3) == vector<int>{1, 5, 3, 4, 2}));
    assert((smallestWithSwaps({3, 2, 1}, 1) == vector<int>{2, 3, 1}));

    for (int n = 1; n <= 8; ++n) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        vector<vector<int>> bestFor(n);        // first permutation (in list order) with exactly k ascents
        do {
            int a = ascents(p);
            if (bestFor[a].empty()) bestFor[a] = p;
        } while (next_permutation(p.begin(), p.end()));
        for (int k = 0; k < n; ++k) assert(bestFor[k] == smallestWithAscents(n, k));
    }
    mt19937 rng(41);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 6, k = rng() % 8;
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        shuffle(p.begin(), p.end(), rng);
        assert(smallestWithSwaps(p, k) == smallestWithSwapsBySearch(p, k));
        int r = rng() % 20, m = 1 + rng() % 12;
        auto q = rotateLeft(m, r);
        vector<int> sorted = q;
        sort(sorted.begin(), sorted.end());
        for (int i = 0; i < m; ++i) assert(sorted[i] == i + 1);
        assert(cycleCount(q) == std::gcd(m, r % m == 0 ? m : r % m));
    }
    cout << "Smallest-with-k-ascents matched a scan of every permutation up to n = 8, the swap greedy matched a full search, and rotations are permutations with gcd(n, r) cycles.\n";
}
