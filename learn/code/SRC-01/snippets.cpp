// Short pieces quoted in SRC-01. Each region compiles and is checked by the asserts in main.
#include <bits/stdc++.h>
using namespace std;

// [region search-template]
// The shape of every complete search: generate a candidate, test it, keep the best (or count it).
long long bestOver(const vector<int>& candidates, const function<bool(int)>& valid, const function<long long(int)>& score) {
    long long best = LLONG_MIN;                      // "nothing found yet"
    for (int c : candidates) {
        if (!valid(c)) continue;                     // the test
        best = max(best, score(c));                  // keep the best
    }
    return best;
}
// [endregion]

// [region early-exit]
// When one valid candidate is enough, stop at the first one: return from the function.
bool hasPairWithSum(const vector<int>& a, int target) {
    int n = a.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (a[i] + a[j] == target) return true;  // no need to look further
    return false;
}
// [endregion]

// [region submasks]
// Every subset of a given set `mask`, including the empty one. A set with b elements has 2^b of them.
int countSubmasks(int mask) {
    int count = 0;
    for (int sub = mask;; sub = (sub - 1) & mask) {  // (sub - 1) & mask steps to the next smaller submask
        ++count;
        if (sub == 0) break;
    }
    return count;
}
// [endregion]

// [region compare-loop]
// Run a quick solution and a slow one on many small random inputs. Return the first input they disagree on.
optional<vector<int>> firstDisagreement(const function<long long(const vector<int>&)>& quick,
                                        const function<long long(const vector<int>&)>& slow, int rounds, int maxN) {
    mt19937 rng(12345);
    for (int round = 0; round < rounds; ++round) {
        vector<int> input(rng() % (maxN + 1));
        for (int& x : input) x = rng() % 10;
        if (quick(input) != slow(input)) return input;
    }
    return nullopt;
}
// [endregion]

// [region pair-lookup]
// Count pairs i < j with a[i] + a[j] == target in about n steps: remember what came before.
long long pairsWithSum(const vector<int>& a, long long target) {
    unordered_map<long long, long long> seen;          // value -> how many earlier positions hold it
    long long count = 0;
    for (long long x : a) {
        auto it = seen.find(target - x);
        if (it != seen.end()) count += it->second;     // every earlier partner makes one pair
        ++seen[x];                                     // add x after the lookup, so j never pairs with itself
    }
    return count;
}
// [endregion]

int main() {
    vector<int> c = {1, 2, 3, 4, 5, 6};
    long long best = bestOver(c, [](int x) { return x % 2 == 0; }, [](int x) { return (long long)x * x; });
    assert(best == 36);
    assert(bestOver(c, [](int x) { return x > 100; }, [](int x) { return (long long)x; }) == LLONG_MIN);
    assert(hasPairWithSum({3, 9, 4}, 13) && !hasPairWithSum({3, 9, 4}, 20));
    for (int mask : {0, 1, 5, 7, 0b101101}) assert(countSubmasks(mask) == (1 << popcount((unsigned)mask)));
    auto quickMax = [](const vector<int>& v) { return v.empty() ? 0LL : (long long)*max_element(v.begin(), v.end()); };
    auto slowMax = [](const vector<int>& v) { long long m = 0; for (int x : v) if (x > m) m = x; return m; };
    auto brokenMax = [](const vector<int>& v) { long long m = 1; for (int x : v) if (x > m) m = x; return m; };
    assert(!firstDisagreement(quickMax, slowMax, 500, 6).has_value());
    assert(firstDisagreement(quickMax, brokenMax, 500, 6).has_value());
    {
        mt19937 r(4242);
        for (int t = 0; t < 500; ++t) {
            vector<int> v(r() % 9);
            for (int& x : v) x = r() % 6;
            long long t0 = r() % 11, slow = 0;
            for (size_t i = 0; i < v.size(); ++i) for (size_t j = i + 1; j < v.size(); ++j) slow += v[i] + v[j] == t0;
            assert(pairsWithSum(v, t0) == slow);
        }
    }
    cout << "snippets ok\n";
}
