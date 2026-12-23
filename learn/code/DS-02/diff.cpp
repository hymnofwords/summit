// DS-02.03: difference arrays. Many range updates, one pass to read the result.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region range-add]
// To add x to a[l..r] (inclusive), plant +x at l and -x just after r. A running sum later spreads the +x over the range.
struct RangeAdd {
    vector<ll> D;                                   // D[i] = a[i] - a[i-1], with one spare slot at the end
    explicit RangeAdd(int n) : D(n + 1, 0) {}
    void add(int l, int r, ll x) { D[l] += x; D[r + 1] -= x; }
    vector<ll> result() const {                     // the prefix sums of D are the final values
        vector<ll> a(D.size() - 1);
        ll run = 0;
        for (size_t i = 0; i + 1 < D.size(); ++i) { run += D[i]; a[i] = run; }
        return a;
    }
};
// [endregion]

// [region from-array]
// Start from an array that already has values: its difference array is D[i] = a[i] - a[i-1].
vector<ll> toDifference(const vector<ll>& a) {
    vector<ll> D(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); ++i) D[i] = a[i] - (i ? a[i - 1] : 0);
    D[a.size()] = 0;
    return D;
}
// [endregion]

// [region busiest-moment]
// Intervals [start, end] on a timeline: how many are open at the busiest moment? Plant +1 at start, -1 after end.
int busiest(const vector<pair<int, int>>& intervals, int horizon) {
    vector<int> D(horizon + 2, 0);
    for (auto [s, e] : intervals) { ++D[s]; --D[e + 1]; }
    int open = 0, best = 0;
    for (int t = 0; t <= horizon; ++t) { open += D[t]; best = max(best, open); }
    return best;
}
// [endregion]

// [region step-of-steps]
// Adding 1, 2, 3, ... along a range is a difference of differences: plant on a second layer, then sum twice.
vector<ll> addRamp(int n, const vector<tuple<int, int>>& ranges) {
    vector<ll> D2(n + 3, 0);
    for (auto [l, r] : ranges) {                    // adds 1 at l, 2 at l+1, ..., (r-l+1) at r
        D2[l] += 1;
        D2[r + 1] -= (r - l + 2);
        D2[r + 2] += (r - l + 1);
    }
    vector<ll> a(n);
    ll slope = 0, value = 0;
    for (int i = 0; i < n; ++i) { slope += D2[i]; value += slope; a[i] = value; }
    return a;
}
// [endregion]

int main() {
    RangeAdd R(10);
    R.add(2, 5, 4);
    R.add(4, 8, 3);
    R.add(0, 9, 1);
    R.add(7, 7, -2);
    vector<ll> a = R.result();
    cout << "| i | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |\n|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|\n| D[i] |";
    for (ll d : R.D) cout << " " << d << " |";
    cout << "\n| a[i] |";
    for (ll v : a) cout << " " << v << " |";
    cout << " – |\n\n";
    vector<ll> slow(10, 0);
    for (auto [l, r, x] : vector<tuple<int, int, ll>>{{2, 5, 4}, {4, 8, 3}, {0, 9, 1}, {7, 7, -2}})
        for (int i = l; i <= r; ++i) slow[i] += x;
    assert(a == slow);
    assert(a[4] == 8 && a[7] == 2 && a[9] == 1);

    mt19937_64 rng(21);
    for (int t = 0; t < 1000; ++t) {
        int n = 1 + rng() % 25, m = rng() % 15;
        RangeAdd Q(n);
        vector<ll> check(n, 0);
        for (int k = 0; k < m; ++k) {
            int l = rng() % n, r = l + rng() % (n - l);
            ll x = (ll)(rng() % 21) - 10;
            Q.add(l, r, x);
            for (int i = l; i <= r; ++i) check[i] += x;
        }
        assert(Q.result() == check);
        vector<ll> D = toDifference(check);
        vector<ll> back(n);
        ll run = 0;
        for (int i = 0; i < n; ++i) { run += D[i]; back[i] = run; }
        assert(back == check);
    }
    cout << "The difference array matched slow range adds on 1000 random cases, and toDifference undid itself.\n\n";

    vector<ll> arr = {5, 5, 9, 9, 9, 2, 4};
    vector<ll> D = toDifference(arr);
    cout << "| i | 0 | 1 | 2 | 3 | 4 | 5 | 6 |\n|---|---:|---:|---:|---:|---:|---:|---:|\n| a[i] |";
    for (ll v : arr) cout << " " << v << " |";
    cout << "\n| D[i] = a[i] - a[i-1] |";
    for (size_t i = 0; i < arr.size(); ++i) cout << " " << D[i] << " |";
    cout << "\n\n";
    assert(D[0] == 5 && D[1] == 0 && D[2] == 4 && D[5] == -7);

    vector<pair<int, int>> meetings = {{9, 11}, {10, 12}, {10, 10}, {11, 13}, {14, 15}, {12, 14}};
    cout << "Meetings (start, end): ";
    for (auto [s, e] : meetings) cout << "(" << s << "," << e << ") ";
    cout << "\nMost meetings open at the same hour: " << busiest(meetings, 24) << ".\n\n";
    assert(busiest(meetings, 24) == 3);
    for (int t = 0; t < 500; ++t) {
        int m = 1 + rng() % 8;
        vector<pair<int, int>> iv;
        for (int k = 0; k < m; ++k) { int s = rng() % 20, e = s + rng() % (20 - s); iv.push_back({s, e}); }
        int slowBest = 0;
        for (int h = 0; h <= 19; ++h) {
            int open = 0;
            for (auto [s, e] : iv) open += s <= h && h <= e;
            slowBest = max(slowBest, open);
        }
        assert(busiest(iv, 20) == slowBest);
    }

    vector<ll> ramp = addRamp(10, {{2, 5}, {4, 8}});
    cout << "| i | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |\n|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|\n| ramps added on [2,5] and [4,8] |";
    for (ll v : ramp) cout << " " << v << " |";
    cout << "\n";
    vector<ll> slowRamp(10, 0);
    for (auto [l, r] : vector<pair<int, int>>{{2, 5}, {4, 8}})
        for (int i = l; i <= r; ++i) slowRamp[i] += i - l + 1;
    assert(ramp == slowRamp);
}
