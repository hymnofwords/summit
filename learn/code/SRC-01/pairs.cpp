// SRC-01.03: pairs and triples, each unordered group exactly once.
#include <bits/stdc++.h>
using namespace std;

// [region pairs]
// Count pairs of positions i < j whose sum is divisible by k.
long long pairsDivisible(const vector<int>& a, int k) {
    long long count = 0;
    int n = a.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)          // j starts after i: each pair is seen once
            if ((a[i] + a[j]) % k == 0) ++count;
    return count;
}
// [endregion]

// [region triangles]
// Count triples of positions i < j < k that can be the sides of a triangle with positive area.
long long triangles(const vector<int>& a) {
    long long count = 0;
    int n = a.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            for (int k = j + 1; k < n; ++k) {
                long long x = a[i], y = a[j], z = a[k];
                if (x + y > z && x + z > y && y + z > x) ++count;   // all three inequalities
            }
    return count;
}
// [endregion]

// [region triangles-sorted]
// Sort first. For sorted sides x <= y <= z only x + y > z can fail, and once it fails for some k
// it fails for every larger k, so the innermost loop can stop. `tests` counts the checks made.
long long trianglesSorted(vector<int> a, long long& tests) {
    sort(a.begin(), a.end());
    long long count = 0;
    int n = a.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            for (int k = j + 1; k < n; ++k) {
                ++tests;
                if (a[i] + a[j] > a[k]) ++count;
                else break;                              // larger k only makes a[k] bigger
            }
    return count;
}
// [endregion]

int main() {
    // The listing of pairs and triples for five items.
    int n = 5;
    cout << "pairs i < j for n = 5: ";
    for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) cout << i << j << " ";
    cout << "\ntriples i < j < k for n = 5: ";
    for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) for (int k = j + 1; k < n; ++k) cout << i << j << k << " ";
    cout << "\n\n| loops | pair iterations | triple iterations |\n|---|---:|---:|\n";
    for (int m : {5, 10, 100}) {
        long long all2 = 0, ne2 = 0, lt2 = 0, all3 = 0, lt3 = 0;
        for (int i = 0; i < m; ++i) for (int j = 0; j < m; ++j) { ++all2; if (i != j) ++ne2; if (i < j) ++lt2; }
        for (int i = 0; i < m; ++i) for (int j = 0; j < m; ++j) for (int k = 0; k < m; ++k) ++all3;
        for (int i = 0; i < m; ++i) for (int j = i + 1; j < m; ++j) for (int k = j + 1; k < m; ++k) ++lt3;
        cout << "| n = " << m << ", every index from 0 to n-1 | " << all2 << " | " << all3 << " |\n";
        cout << "| n = " << m << ", i != j (ordered pairs) | " << ne2 << " | |\n";
        cout << "| n = " << m << ", i < j (pairs), i < j < k (triples) | " << lt2 << " | " << lt3 << " |\n";
    }
    vector<int> a = {2, 3, 4, 5, 10};
    cout << "\narray 2 3 4 5 10: pairs with sum divisible by 3 = " << pairsDivisible(a, 3)
         << ", triangle triples = " << triangles(a) << "\n";
    assert(pairsDivisible(a, 3) == 4 && triangles(a) == 3);
    {
        mt19937 rng2(777);
        cout << "\n| n | triples i < j < k | checks with the sorted early stop | same count |\n|---:|---:|---:|:---:|\n";
        for (int m : {20, 60, 200}) {
            vector<int> v(m);
            for (int& x : v) x = 1 + rng2() % 1000;
            long long tests = 0, all = (long long)m * (m - 1) * (m - 2) / 6;
            bool same = trianglesSorted(v, tests) == triangles(v);
            assert(same);
            cout << "| " << m << " | " << all << " | " << tests << " | " << (same ? "yes" : "NO") << " |\n";
        }
    }
    // Brute check of the two functions against ordered loops divided by the symmetry factor.
    mt19937 rng(20261225);
    for (int t = 0; t < 2000; ++t) {
        int m = rng() % 9;
        vector<int> v(m);
        for (int& x : v) x = 1 + rng() % 9;
        int k = 1 + rng() % 5;
        long long ordered = 0, tri = 0;
        for (int i = 0; i < m; ++i) for (int j = 0; j < m; ++j) if (i != j && (v[i] + v[j]) % k == 0) ++ordered;
        for (int i = 0; i < m; ++i) for (int j = 0; j < m; ++j) for (int l = 0; l < m; ++l)
            if (i != j && j != l && i != l && v[i] + v[j] > v[l] && v[i] + v[l] > v[j] && v[j] + v[l] > v[i]) ++tri;
        assert(ordered == 2 * pairsDivisible(v, k) && tri == 6 * triangles(v));
    }
    cout << "ordered loops divided by 2 and by 6 agree on 2000 random arrays\n";
}
