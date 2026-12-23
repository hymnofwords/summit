// Snippets for SRC-05 (binary search on the answer). Every region is shown in an article; main() checks them.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region first-true]
// The smallest x in (lo, hi] with ok(x) true. Needs: ok is false...false true...true on (lo, hi],
// lo is a "no" and hi is a "yes" (either may be imaginary: ok is never called on lo or hi).
template <class F> ll firstTrue(ll lo, ll hi, F ok) {
    while (hi - lo > 1) {
        ll mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid; else lo = mid;
    }
    return hi;
}
// [endregion]

// [region last-true]
// The largest x in [lo, hi) with ok(x) true. Needs: ok is true...true false...false,
// lo is a "yes" and hi is a "no" (either may be imaginary).
template <class F> ll lastTrue(ll lo, ll hi, F ok) {
    while (hi - lo > 1) {
        ll mid = lo + (hi - lo) / 2;
        if (ok(mid)) lo = mid; else hi = mid;
    }
    return lo;
}
// [endregion]

// [region count-flips]
// How many times does ok change its answer between neighbouring values of x in [lo, hi]? A usable check flips once.
template <class F> int countFlips(ll lo, ll hi, F ok) {
    int flips = 0;
    for (ll x = lo + 1; x <= hi; ++x) flips += ok(x) != ok(x - 1);
    return flips;
}
// [endregion]

// [region ancestor-path]
// Weights grow from the root down. For vertex v and a value P, find the vertex on the path root..v
// closest to the root whose weight is at least P (v itself counts), or -1.
// The DFS keeps the path as an array of weights; the array is sorted, so lower_bound answers each query.
struct Family {
    vector<vector<int>> child;
    vector<ll> weight;
    vector<vector<pair<ll, int>>> asked;     // asked[v] = list of (P, query index)
    vector<int> answer;
    vector<ll> pathWeight;                   // weights along the current root-to-vertex path
    vector<int> pathVertex;

    void dfs(int v) {
        pathWeight.push_back(weight[v]);
        pathVertex.push_back(v);
        for (auto [P, q] : asked[v]) {
            int at = (int)(lower_bound(pathWeight.begin(), pathWeight.end(), P) - pathWeight.begin());
            answer[q] = at == (int)pathWeight.size() ? -1 : pathVertex[at];
        }
        for (int c : child[v]) dfs(c);
        pathWeight.pop_back();
        pathVertex.pop_back();
    }
};
// [endregion]

// [region tank-check]
// A trip made of events. 'D' = drive km kilometres, using `amount` litres per kilometre plus every leak so far;
// 'L' = a leak starts, losing `amount` more litres per kilometre; 'F' = fill the tank; 'M' = a mechanic fixes all leaks.
struct Event { char kind; double km; double amount; };

bool reachesGoal(const vector<Event>& trip, double capacity) {
    double fuel = capacity, leaking = 0;
    for (const Event& e : trip) {
        if (e.kind == 'D') {
            fuel -= e.km * (e.amount + leaking);
            if (fuel < 0) return false;          // ran dry on the road
        } else if (e.kind == 'L') leaking += e.amount;
        else if (e.kind == 'F') fuel = capacity;
        else leaking = 0;                        // 'M'
    }
    return true;
}
// [endregion]

// [region tank-search]
// Smallest tank (to about 1e-9) that reaches the goal. Bigger tanks never do worse, so "reaches" flips once.
double smallestTank(const vector<Event>& trip, double upper) {
    double lo = 0, hi = upper;                   // lo: too small, hi: big enough
    for (int round = 0; round < 60; ++round) {
        double mid = (lo + hi) / 2;
        if (reachesGoal(trip, mid)) hi = mid; else lo = mid;
    }
    return hi;
}
// [endregion]

// [region bottleneck]
// Roads between towns 0..n-1, each with a weight limit... here the question is the smallest W such that towns 0 and n-1
// are connected using only roads with weight <= W. The check is a connectivity test; any graph search would do.
struct Road { int a, b; ll w; };

bool connectedUsing(int n, const vector<Road>& roads, ll W) {
    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);
    function<int(int)> find = [&](int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); };
    for (const Road& r : roads) if (r.w <= W) parent[find(r.a)] = find(r.b);
    return find(0) == find(n - 1);
}

// Returns -1 when no set of roads connects them.
ll smallestBottleneck(int n, const vector<Road>& roads, ll maxW) {
    if (!connectedUsing(n, roads, maxW)) return -1;
    return firstTrue(-1, maxW, [&](ll W) { return connectedUsing(n, roads, W); });
}
// [endregion]

// [region or-change-points]
// For a fixed start i, OR(a[i..j]) never loses a bit as j grows, so it changes at most 16 times (values below 2^16).
// bitCount[b][j] = how many of a[0..j-1] have bit b. For every bit, binary search for the first j where it appears.
// Returns (j, OR of a[i..j]) for each j where the value changes, in increasing j.
struct OrTable {
    int n;
    vector<array<int, 16>> bitCount;          // bitCount[j][b]
    explicit OrTable(const vector<int>& a) : n((int)a.size()), bitCount(a.size() + 1) {
        for (int b = 0; b < 16; ++b) bitCount[0][b] = 0;
        for (int j = 0; j < n; ++j)
            for (int b = 0; b < 16; ++b) bitCount[j + 1][b] = bitCount[j][b] + (a[j] >> b & 1);
    }
    vector<pair<int, int>> changePoints(int i) const {
        vector<int> firstWith;                // for each bit that ever appears: the first j where it is in the OR
        for (int b = 0; b < 16; ++b) {
            if (bitCount[n][b] - bitCount[i][b] == 0) continue;
            int j = (int)firstTrue(i - 1, n - 1, [&](ll m) { return bitCount[m + 1][b] - bitCount[i][b] >= 1; });
            firstWith.push_back(j);
        }
        sort(firstWith.begin(), firstWith.end());
        firstWith.erase(unique(firstWith.begin(), firstWith.end()), firstWith.end());
        vector<pair<int, int>> out;
        for (int j : firstWith) {
            int value = 0;
            for (int b = 0; b < 16; ++b) if (bitCount[j + 1][b] - bitCount[i][b] >= 1) value |= 1 << b;
            out.push_back({j, value});
        }
        return out;
    }
};
// [endregion]

// [region windows-at-least]
// Values are non-negative, so prefix sums never decrease. For each left end i, the first right end whose
// prefix sum reaches pre[i] + T is found by binary search; every longer window from i also reaches T.
ll windowsAtLeast(const vector<ll>& a, ll T) {
    int n = (int)a.size();
    vector<ll> pre(n + 1, 0);
    for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + a[i];
    ll count = 0;
    for (int i = 0; i < n; ++i) {
        int j = (int)(lower_bound(pre.begin() + i + 1, pre.end(), pre[i] + T) - pre.begin());   // first prefix index with sum >= T
        count += (n + 1) - j;                // right ends j .. n all work
    }
    return count;
}
// [endregion]

int main() {
    mt19937_64 rng(5150);

    // first-true / last-true against a plain scan
    for (int t = 0; t < 2000; ++t) {
        ll lo = (ll)(rng() % 20) - 10, len = 1 + rng() % 30, hi = lo + len;
        ll cut = lo + 1 + (ll)(rng() % len);                      // ok is false below cut and true from cut on
        auto ok = [&](ll x) { return x >= cut; };
        assert(firstTrue(lo, hi, ok) == cut);
        ll want = cut - 1;                                        // the last "yes" of the mirrored check x <= want
        assert(lastTrue(lo - 1, hi, [&](ll x) { return x <= want; }) == want);
    }
    // flips: a monotone check flips once, a decoy flips many times
    assert(countFlips(0, 100, [](ll x) { return x >= 37; }) == 1);
    assert(countFlips(0, 100, [](ll x) { return x % 10 == 0; }) > 10);

    // courier piles with big numbers, checked by closed forms
    {
        auto hours = [](const vector<ll>& p, ll s) { ll h = 0; for (ll v : p) h += (v + s - 1) / s; return h; };
        vector<ll> one = {1000000000};
        assert(firstTrue(0, 1000000000, [&](ll s) { return hours(one, s) <= 1; }) == 1000000000);
        assert(firstTrue(0, 1000000000, [&](ll s) { return hours(one, s) <= 1000000000; }) == 1);
        vector<ll> three = {1000000000, 1000000000, 1000000000};
        ll s = firstTrue(0, 1000000000, [&](ll v) { return hours(three, v) <= 3000000; });
        assert(hours(three, s) <= 3000000 && hours(three, s - 1) > 3000000);
    }

    // ancestor-path against climbing the tree
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 25;
        Family f;
        f.child.assign(n, {});
        f.weight.assign(n, 0);
        vector<int> par(n, -1);
        f.weight[0] = rng() % 5;
        for (int v = 1; v < n; ++v) {
            par[v] = rng() % v;
            f.weight[v] = f.weight[par[v]] + 1 + rng() % 4;
            f.child[par[v]].push_back(v);
        }
        int q = 1 + rng() % 20;
        f.asked.assign(n, {});
        f.answer.assign(q, -2);
        vector<pair<int, ll>> qs(q);
        for (int i = 0; i < q; ++i) {
            qs[i] = {(int)(rng() % n), (ll)(rng() % (f.weight[0] + 40))};
            f.asked[qs[i].first].push_back({qs[i].second, i});
        }
        f.dfs(0);
        for (int i = 0; i < q; ++i) {
            int v = qs[i].first, best = -1;
            for (int u = v; u != -1; u = par[u]) if (f.weight[u] >= qs[i].second) best = u;   // keep the one closest to the root
            assert(f.answer[i] == best);
        }
    }

    // the tank: bisect against the longest stretch between fills
    for (int t = 0; t < 300; ++t) {
        vector<Event> trip;
        int len = 1 + rng() % 12;
        for (int i = 0; i < len; ++i) {
            int k = rng() % 8;
            if (k < 4) trip.push_back({'D', 1.0 + rng() % 20, 0.5 + (rng() % 10) / 4.0});
            else if (k == 4) trip.push_back({'L', 0, 0.25 + (rng() % 4) / 4.0});
            else if (k == 5) trip.push_back({'F', 0, 0});
            else if (k == 6) trip.push_back({'M', 0, 0});
            else trip.push_back({'D', 2.0, 1.0});
        }
        double need = 0, used = 0, leaking = 0;                  // the longest stretch between fills, by direct summing
        for (const Event& e : trip) {
            if (e.kind == 'D') { used += e.km * (e.amount + leaking); need = max(need, used); }
            else if (e.kind == 'L') leaking += e.amount;
            else if (e.kind == 'F') used = 0;
            else leaking = 0;
        }
        double got = smallestTank(trip, 100000.0);
        assert(fabs(got - need) < 1e-6);
        assert(reachesGoal(trip, got + 1e-6));
        if (need > 1e-3) assert(!reachesGoal(trip, need - 1e-3));
    }

    // the bottleneck: against sorting the roads and joining until the ends meet
    for (int t = 0; t < 400; ++t) {
        int n = 2 + rng() % 8, m = rng() % 14;
        vector<Road> roads(m);
        for (auto& r : roads) r = {(int)(rng() % n), (int)(rng() % n), (ll)(1 + rng() % 30)};
        ll maxW = 30;
        ll got = smallestBottleneck(n, roads, maxW);
        vector<Road> sorted = roads;
        sort(sorted.begin(), sorted.end(), [](const Road& x, const Road& y) { return x.w < y.w; });
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
        ll want = -1;
        for (const Road& r : sorted) {
            p[find(r.a)] = find(r.b);
            if (find(0) == find(n - 1)) { want = r.w; break; }
        }
        assert(got == want);                                     // n >= 2, so towns 0 and n-1 are different towns
    }

    // or-change-points against a plain scan, and the example array
    {
        vector<int> a = {5, 1, 4, 2, 2, 0, 4, 3, 1, 2};
        OrTable T(a);
        auto cp = T.changePoints(6);
        assert((cp == vector<pair<int, int>>{{6, 4}, {7, 7}}));
        auto cp0 = T.changePoints(0);
        assert((cp0 == vector<pair<int, int>>{{0, 5}, {3, 7}}));
    }
    for (int t = 0; t < 400; ++t) {
        int n = 1 + rng() % 30;
        vector<int> a(n);
        for (int& v : a) v = rng() % (1 + (1 << (1 + rng() % 16))) % 65536;
        OrTable T(a);
        for (int i = 0; i < n; ++i) {
            vector<pair<int, int>> want;
            int cur = 0;
            for (int j = i; j < n; ++j) {
                int next = cur | a[j];
                if (next != cur || j == i) {
                    if (j == i && next == 0) { cur = 0; continue; }          // an all-zero start has no change yet
                    want.push_back({j, next});
                }
                cur = next;
            }
            auto got = T.changePoints(i);
            assert(got == want);
            assert(got.size() <= 16);
        }
    }

    // windows with sum at least T against counting every window
    for (int t = 0; t < 500; ++t) {
        int n = rng() % 20;
        vector<ll> a(n);
        for (ll& v : a) v = rng() % 6;
        ll T = 1 + rng() % 15;
        ll want = 0;
        for (int i = 0; i < n; ++i) { ll s = 0; for (int j = i; j < n; ++j) { s += a[j]; want += s >= T; } }
        assert(windowsAtLeast(a, T) == want);
    }
    cout << "snippets ok\n";
}
