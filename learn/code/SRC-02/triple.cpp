// SRC-02.04: fix one value, then close in with two pointers on the rest.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region triple-exists]
// Sorted input: positions i < j < k with a[i] + a[j] + a[k] == target, or {-1, -1, -1}.
array<int, 3> findTriple(const vector<ll>& a, ll target) {
    int n = (int)a.size();
    for (int i = 0; i + 2 < n; ++i) {
        int j = i + 1, k = n - 1;
        while (j < k) {
            ll s = a[i] + a[j] + a[k];
            if (s == target) return {i, j, k};
            if (s < target) ++j;
            else --k;
        }
    }
    return {-1, -1, -1};
}
// [endregion]

// [region count-triples]
// Number of triples of positions (i < j < k) with total at most limit. Sorts a copy first.
ll countTriplesAtMost(vector<ll> a, ll limit) {
    sort(a.begin(), a.end());
    int n = (int)a.size();
    ll count = 0;
    for (int i = 0; i + 2 < n; ++i) {
        int j = i + 1, k = n - 1;
        while (j < k) {
            if (a[i] + a[j] + a[k] <= limit) { count += k - j; ++j; }     // a[j] works with every k' in (j, k]
            else --k;
        }
    }
    return count;
}
// [endregion]

// [region closest-triple]
// The smallest |sum - target| over all triples of positions. Sorts a copy first (needs n >= 3).
ll closestTripleGap(vector<ll> a, ll target) {
    sort(a.begin(), a.end());
    int n = (int)a.size();
    ll best = LLONG_MAX;
    for (int i = 0; i + 2 < n; ++i) {
        int j = i + 1, k = n - 1;
        while (j < k) {
            ll s = a[i] + a[j] + a[k];
            best = min(best, llabs(s - target));
            if (s == target) return 0;
            if (s < target) ++j;
            else --k;
        }
    }
    return best;
}
// [endregion]

// [region distinct-triples]
// Every triple of values with the given sum, each listed once (sorted input, duplicates allowed).
vector<array<ll, 3>> distinctTriples(const vector<ll>& a, ll target) {
    vector<array<ll, 3>> out;
    int n = (int)a.size();
    for (int i = 0; i + 2 < n; ++i) {
        if (i > 0 && a[i] == a[i - 1]) continue;              // same first value as last round
        int j = i + 1, k = n - 1;
        while (j < k) {
            ll s = a[i] + a[j] + a[k];
            if (s < target) ++j;
            else if (s > target) --k;
            else {
                out.push_back({a[i], a[j], a[k]});
                ll left = a[j], right = a[k];
                while (j < k && a[j] == left) ++j;
                while (j < k && a[k] == right) --k;
            }
        }
    }
    return out;
}
// [endregion]

// [region triangles]
// How many triples of sticks (by position) can form a triangle with positive area? Sides are positive.
// Fix the longest side a[k]; any two shorter sticks i < j < k with a[i] + a[j] > a[k] work.
ll countTriangles(vector<ll> a) {
    sort(a.begin(), a.end());
    ll count = 0;
    for (int k = 2; k < (int)a.size(); ++k) {
        int i = 0, j = k - 1;
        while (i < j) {
            if (a[i] + a[j] > a[k]) { count += j - i; --j; }    // a[j] works with every i' in [i, j)
            else ++i;
        }
    }
    return count;
}
// [endregion]

int main() {
    vector<ll> a = {-7, -2, 0, 1, 3, 4, 8, 9};
    ll target = 5;
    cout << "Looking for three values that add up to 5 in -7 -2 0 1 3 4 8 9:\n\n| i | a[i] | j | k | sum | move |\n|---:|---:|---:|---:|---:|---|\n";
    {
        int n = (int)a.size();
        bool found = false;
        for (int i = 0; i + 2 < n && !found; ++i) {
            int j = i + 1, k = n - 1;
            while (j < k) {
                ll s = a[i] + a[j] + a[k];
                string mv = s == target ? "found" : s < target ? "j moves right" : "k moves left";
                cout << "| " << i << " | " << a[i] << " | " << j << " | " << k << " | " << s << " | " << mv << " |\n";
                if (s == target) { found = true; break; }
                if (s < target) ++j; else --k;
            }
        }
    }
    auto t3 = findTriple(a, target);
    assert(t3[0] >= 0 && a[t3[0]] + a[t3[1]] + a[t3[2]] == target);
    cout << "\nFound the triple " << a[t3[0]] << " + " << a[t3[1]] << " + " << a[t3[2]] << ".\n\n";
    assert(findTriple(a, 100)[0] == -1);

    vector<ll> raw = {6, 1, 5, 3, 3, 8, 2};
    cout << "Triples with total at most 11 in 6 1 5 3 3 8 2 (sorted: 1 2 3 3 5 6 8):\n\n| i | a[i] | pairs found for this i |\n|---:|---:|---:|\n";
    {
        vector<ll> s = raw;
        sort(s.begin(), s.end());
        ll total = 0;
        for (int i = 0; i + 2 < (int)s.size(); ++i) {
            int j = i + 1, k = (int)s.size() - 1;
            ll here = 0;
            while (j < k) {
                if (s[i] + s[j] + s[k] <= 11) { here += k - j; ++j; }
                else --k;
            }
            total += here;
            cout << "| " << i << " | " << s[i] << " | " << here << " |\n";
        }
        assert(total == countTriplesAtMost(raw, 11));
        cout << "\nTotal: " << total << " triples.\n\n";
        assert(total == 16);
    }
    assert(closestTripleGap(raw, 100) == 100 - (8 + 6 + 5));
    cout << "Closest triple total to 100 is off by " << closestTripleGap(raw, 100) << ".\n\n";

    vector<ll> dup = {-2, -2, 0, 0, 1, 1, 2, 2, 3};
    auto trip = distinctTriples(dup, 2);
    cout << "Distinct triples with sum 2 in -2 -2 0 0 1 1 2 2 3:";
    for (auto& t : trip) cout << " (" << t[0] << "," << t[1] << "," << t[2] << ")";
    cout << "\n\n";
    assert(trip.size() == 4);

    vector<ll> sticks = {2, 3, 4, 5, 9, 10};
    cout << "Triangles from sticks 2 3 4 5 9 10: " << countTriangles(sticks) << ".\n\n";
    assert(countTriangles(sticks) == 7);

    mt19937_64 rng(311);
    for (int t = 0; t < 3000; ++t) {
        int n = 3 + rng() % 8;
        vector<ll> v(n);
        for (ll& x : v) x = (ll)(rng() % 15) - 6;
        vector<ll> pos(n);
        for (int i = 0; i < n; ++i) pos[i] = 1 + rng() % 9;
        ll tg = (ll)(rng() % 31) - 12;
        vector<ll> s = v;
        sort(s.begin(), s.end());
        bool exists = false;
        ll cnt = 0, gap = LLONG_MAX, tri = 0;
        set<array<ll, 3>> uniq;
        vector<ll> sp = pos;
        sort(sp.begin(), sp.end());
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                for (int k = j + 1; k < n; ++k) {
                    ll sum = s[i] + s[j] + s[k];
                    exists |= sum == tg;
                    cnt += sum <= tg;
                    gap = min(gap, llabs(sum - tg));
                    if (sum == tg) uniq.insert({s[i], s[j], s[k]});
                    tri += sp[i] + sp[j] > sp[k];
                }
        auto f = findTriple(s, tg);
        assert((f[0] >= 0) == exists);
        if (exists) assert(f[0] < f[1] && f[1] < f[2] && s[f[0]] + s[f[1]] + s[f[2]] == tg);
        assert(countTriplesAtMost(v, tg) == cnt);
        assert(closestTripleGap(v, tg) == gap);
        auto dt = distinctTriples(s, tg);
        set<array<ll, 3>> got(dt.begin(), dt.end());
        assert(got == uniq && dt.size() == uniq.size());
        assert(countTriangles(pos) == tri);
    }
    cout << "All five routines matched triple loops on 3000 random arrays.\n";
}
