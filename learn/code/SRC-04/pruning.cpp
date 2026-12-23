// SRC-04.03: pruning. Stop a branch as soon as it can no longer lead to an answer.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region plain-search]
// Count the subsets of a[] (positive numbers) whose sum is exactly target. Every item is either taken or skipped,
// and nothing is checked until all items have been decided.
struct Plain {
    const vector<ll>& a;
    ll target, count = 0;
    long long calls = 0;
    Plain(const vector<ll>& values, ll t) : a(values), target(t) {}
    void go(int i, ll sum) {
        ++calls;
        if (i == (int)a.size()) { if (sum == target) ++count; return; }
        go(i + 1, sum + a[i]);        // take item i
        go(i + 1, sum);               // skip item i
    }
};
// [endregion]

// [region pruned-search]
// The same count with two cut-offs. Because all numbers are positive:
//  1. if the sum so far already passes the target, adding more can never bring it back, so stop;
//  2. if even taking every remaining item cannot reach the target, stop.
// `rest[i]` is the total of a[i], a[i+1], ... so the second test costs one comparison.
struct Pruned {
    const vector<ll>& a;
    vector<ll> rest;
    ll target, count = 0;
    long long calls = 0;
    Pruned(const vector<ll>& values, ll t) : a(values), rest(values.size() + 1, 0), target(t) {
        for (int i = (int)a.size() - 1; i >= 0; --i) rest[i] = rest[i + 1] + a[i];
    }
    void go(int i, ll sum) {
        ++calls;
        if (sum > target) return;                    // cut-off 1: too big already
        if (sum + rest[i] < target) return;          // cut-off 2: cannot reach the target any more
        if (i == (int)a.size()) { ++count; return; } // here sum == target, since both cut-offs passed
        go(i + 1, sum + a[i]);
        go(i + 1, sum);
    }
};
// [endregion]

// [region first-answer]
// Sometimes one answer is enough. Returning true up the chain stops the whole search at the first success.
bool findSubset(const vector<ll>& a, const vector<ll>& rest, int i, ll sum, ll target, vector<int>& chosen) {
    if (sum > target || sum + rest[i] < target) return false;
    if (i == (int)a.size()) return true;
    chosen.push_back(i);
    if (findSubset(a, rest, i + 1, sum + a[i], target, chosen)) return true;
    chosen.pop_back();
    return findSubset(a, rest, i + 1, sum, target, chosen);
}
// [endregion]

// [region brute-subsets]
// A second opinion: test every subset with a bit mask.
ll bruteCount(const vector<ll>& a, ll target) {
    int n = a.size();
    ll count = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        ll s = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) s += a[i];
        count += s == target;
    }
    return count;
}
// [endregion]

int main() {
    vector<ll> a = {3, 34, 4, 12, 5, 2};
    Plain p(a, 9);
    p.go(0, 0);
    Pruned q(a, 9);
    q.go(0, 0);
    cout << "Subsets of {3, 34, 4, 12, 5, 2} with sum 9:\n\n| method | answer | calls |\n|---|---:|---:|\n";
    cout << "| plain | " << p.count << " | " << p.calls << " |\n| pruned | " << q.count << " | " << q.calls << " |\n";
    assert(p.count == 2 && q.count == 2 && p.count == bruteCount(a, 9));

    vector<ll> rest(a.size() + 1, 0);
    for (int i = (int)a.size() - 1; i >= 0; --i) rest[i] = rest[i + 1] + a[i];
    vector<int> chosen;
    bool ok = findSubset(a, rest, 0, 0, 9, chosen);
    cout << "\nFirst subset found (in the order the search tries things):";
    ll check = 0;
    for (int i : chosen) { cout << " " << a[i]; check += a[i]; }
    cout << "\n";
    assert(ok && check == 9);

    cout << "\nThe same search on 20 numbers, in the order given and sorted from large to small (target = half the total):\n\n| numbers | answer | plain calls | pruned calls |\n|---|---:|---:|---:|\n";
    mt19937 rng(20270106);
    for (int round = 0; round < 3; ++round) {
        vector<ll> v(20);
        for (auto& x : v) x = 1 + rng() % 50;
        ll total = accumulate(v.begin(), v.end(), 0LL);
        ll target = total / 2;
        for (int mode = 0; mode < 2; ++mode) {
            vector<ll> w = v;
            if (mode == 1) sort(w.rbegin(), w.rend());
            Plain pl(w, target);
            pl.go(0, 0);
            Pruned pr(w, target);
            pr.go(0, 0);
            cout << "| random set " << round + 1 << (mode ? ", large first" : ", as given") << " | " << pr.count << " | " << pl.calls << " | " << pr.calls << " |\n";
            assert(pl.count == pr.count && pl.count == bruteCount(w, target));
        }
    }

    long long checked = 0;
    for (int it = 0; it < 3000; ++it, ++checked) {
        int n = 1 + rng() % 10;
        vector<ll> v(n);
        for (auto& x : v) x = 1 + rng() % 8;
        ll total = accumulate(v.begin(), v.end(), 0LL);
        ll target = rng() % (total + 3);
        Plain pl(v, target);
        pl.go(0, 0);
        Pruned pr(v, target);
        pr.go(0, 0);
        assert(pl.count == pr.count && pr.count == bruteCount(v, target));
        assert(pr.calls <= pl.calls);
    }
    cout << "\nPlain, pruned and the mask loop gave the same count on " << checked << " random inputs, and pruning never made more calls.\n";
}
