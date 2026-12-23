// SRC-02.02: a window with two ends that only move forward.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region longest-window]
// Longest stretch holding at most k zeros. The right end grows by one each turn.
// If the window turns bad, the left end moves right until it is good again.
int longestAtMostKZeros(const vector<int>& a, int k) {
    int l = 0, zeros = 0, best = 0;
    for (int r = 0; r < (int)a.size(); ++r) {
        zeros += a[r] == 0;
        while (zeros > k) zeros -= a[l++] == 0;      // drop values from the left until the window is good
        best = max(best, r - l + 1);
    }
    return best;
}
// [endregion]

// [region shortest-window]
// Shortest stretch whose sum is at least S (S >= 1), for NON-NEGATIVE values. Returns 0 if no stretch is long enough.
// Here the window is shrunk while it is still good, because a shorter good window is better.
int shortestWithSumAtLeast(const vector<ll>& a, ll S) {
    ll sum = 0;
    int l = 0, best = INT_MAX;
    for (int r = 0; r < (int)a.size(); ++r) {
        sum += a[r];
        while (sum >= S) {
            best = min(best, r - l + 1);
            sum -= a[l++];
        }
    }
    return best == INT_MAX ? 0 : best;
}
// [endregion]

// [region count-windows]
// Longest stretch, and the NUMBER of stretches, in which (largest - smallest) <= d.
// Every start l..r is good once l is good, so each right end adds r - l + 1 stretches at once.
pair<int, ll> calmStretches(const vector<ll>& a, ll d) {
    multiset<ll> window;
    int l = 0, longest = 0;
    ll count = 0;
    for (int r = 0; r < (int)a.size(); ++r) {
        window.insert(a[r]);
        while (*window.rbegin() - *window.begin() > d) window.erase(window.find(a[l++]));
        longest = max(longest, r - l + 1);
        count += r - l + 1;
    }
    return {longest, count};
}
// [endregion]

// [region fixed-window]
// Windows of exactly k values: add the value that enters, subtract the one that leaves.
// Counts the windows whose total is at least T.
int countHeavyWindows(const vector<ll>& a, int k, ll T) {
    ll sum = 0;
    int heavy = 0;
    for (int r = 0; r < (int)a.size(); ++r) {
        sum += a[r];
        if (r >= k) sum -= a[r - k];
        if (r >= k - 1 && sum >= T) ++heavy;
    }
    return heavy;
}
// [endregion]

int main() {
    vector<int> days = {1, 1, 0, 1, 1, 1, 0, 0, 1, 1, 0, 1};
    int k = 2;
    cout << "Longest stretch with at most " << k << " zeros in 1 1 0 1 1 1 0 0 1 1 0 1:\n\n";
    cout << "| r | a[r] | zeros in window | l after shrinking | window length | best so far |\n|---:|---:|---:|---:|---:|---:|\n";
    {
        int l = 0, zeros = 0, best = 0;
        for (int r = 0; r < (int)days.size(); ++r) {
            zeros += days[r] == 0;
            while (zeros > k) zeros -= days[l++] == 0;
            best = max(best, r - l + 1);
            cout << "| " << r << " | " << days[r] << " | " << zeros << " | " << l << " | " << r - l + 1 << " | " << best << " |\n";
        }
        assert(best == 7 && longestAtMostKZeros(days, k) == 7);
    }
    cout << "\n";

    vector<ll> rain = {4, 1, 6, 2, 7, 3, 5};
    ll S = 12;
    cout << "Shortest stretch of rainfall 4 1 6 2 7 3 5 with total at least " << S << ":\n\n";
    cout << "| r | sum after adding | action |\n|---:|---:|---|\n";
    {
        ll sum = 0;
        int l = 0, best = INT_MAX;
        for (int r = 0; r < (int)rain.size(); ++r) {
            sum += rain[r];
            ll added = sum;
            string act;
            while (sum >= S) {
                best = min(best, r - l + 1);
                act += (act.empty() ? "" : "; ") + string("good, length ") + to_string(r - l + 1) + ", drop a[" + to_string(l) + "]";
                sum -= rain[l++];
            }
            cout << "| " << r << " | " << added << " | " << (act.empty() ? "grow" : act) << " |\n";
        }
        assert(best == 3 && shortestWithSumAtLeast(rain, S) == 3);
    }
    cout << "\nNo stretch reaches 100: answer " << shortestWithSumAtLeast(rain, 100) << ".\n\n";
    assert(shortestWithSumAtLeast(rain, 100) == 0);

    vector<ll> level = {5, 6, 4, 9, 10, 3, 4, 8};
    ll d = 3;
    cout << "Stretches of 5 6 4 9 10 3 4 8 where largest minus smallest is at most " << d << ":\n\n";
    cout << "| r | a[r] | first good l | stretches ending at r | total so far |\n|---:|---:|---:|---:|---:|\n";
    {
        multiset<ll> w;
        int l = 0;
        ll total = 0;
        for (int r = 0; r < (int)level.size(); ++r) {
            w.insert(level[r]);
            while (*w.rbegin() - *w.begin() > d) w.erase(w.find(level[l++]));
            total += r - l + 1;
            cout << "| " << r << " | " << level[r] << " | " << l << " | " << r - l + 1 << " | " << total << " |\n";
        }
        auto res = calmStretches(level, d);
        assert(res.first == 3 && res.second == total);
        cout << "\nLongest: " << res.first << ", number of stretches: " << res.second << ".\n\n";
    }

    vector<ll> sales = {3, 8, 2, 9, 4, 7, 1, 6};
    cout << "Windows of 3 days with total at least 15 in 3 8 2 9 4 7 1 6: " << countHeavyWindows(sales, 3, 15) << ".\n\n";
    assert(countHeavyWindows(sales, 3, 15) == 3);

    mt19937_64 rng(193);
    for (int t = 0; t < 3000; ++t) {
        int n = 1 + rng() % 12;
        vector<int> z(n);
        for (int& x : z) x = rng() % 3 == 0 ? 0 : 1 + rng() % 3;
        vector<ll> v(n), nn(n);
        for (int i = 0; i < n; ++i) { v[i] = (ll)(rng() % 12) - 5; nn[i] = rng() % 8; }
        int kk = rng() % 4, kw = 1 + rng() % n;
        ll dd = rng() % 8, SS = 1 + rng() % 20, TT = (ll)(rng() % 25) - 5;
        int bestZ = 0, bestS = INT_MAX, bestC = 0, heavy = 0;
        ll cnt = 0;
        for (int l = 0; l < n; ++l) {
            int zeros = 0;
            ll sum = 0, mx = LLONG_MIN, mn = LLONG_MAX;
            for (int r = l; r < n; ++r) {
                zeros += z[r] == 0;
                sum += nn[r];
                mx = max(mx, v[r]); mn = min(mn, v[r]);
                if (zeros <= kk) bestZ = max(bestZ, r - l + 1);
                if (sum >= SS) bestS = min(bestS, r - l + 1);
                if (mx - mn <= dd) { bestC = max(bestC, r - l + 1); ++cnt; }
                if (r - l + 1 == kw) {
                    ll tot = 0;
                    for (int q = l; q <= r; ++q) tot += v[q];
                    heavy += tot >= TT;
                }
            }
        }
        assert(longestAtMostKZeros(z, kk) == bestZ);
        assert(shortestWithSumAtLeast(nn, SS) == (bestS == INT_MAX ? 0 : bestS));
        auto cs = calmStretches(v, dd);
        assert(cs.first == bestC && cs.second == cnt);
        assert(countHeavyWindows(v, kw, TT) == heavy);
    }
    cout << "All four routines matched double loops on 3000 random arrays.\n";
}
