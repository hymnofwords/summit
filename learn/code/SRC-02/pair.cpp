// SRC-02.01: two pointers closing in from both ends of a sorted array.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region find-pair]
// On a sorted array: positions (i, j) with i < j and a[i] + a[j] == target, or (-1, -1).
// Too small a total: only a bigger left value can help, so move i right.
// Too big a total: only a smaller right value can help, so move j left.
pair<int, int> findPair(const vector<ll>& a, ll target) {
    int i = 0, j = (int)a.size() - 1;
    while (i < j) {
        ll s = a[i] + a[j];
        if (s == target) return {i, j};
        if (s < target) ++i;
        else --j;
    }
    return {-1, -1};
}
// [endregion]

// [region count-at-most]
// How many pairs of positions (i < j) have a[i] + a[j] <= limit? Works on any order: we sort a copy.
// When the ends fit, a[i] fits with EVERY value from i+1 to j, so add j - i pairs at once.
ll countPairsAtMost(vector<ll> a, ll limit) {
    sort(a.begin(), a.end());
    ll count = 0;
    int i = 0, j = (int)a.size() - 1;
    while (i < j) {
        if (a[i] + a[j] <= limit) { count += j - i; ++i; }
        else --j;
    }
    return count;
}
// [endregion]

// [region closest-pair]
// Smallest |a[i] + a[j] - target| over pairs i < j of a sorted array (needs at least two values).
ll closestPairGap(const vector<ll>& a, ll target) {
    int i = 0, j = (int)a.size() - 1;
    ll best = LLONG_MAX;
    while (i < j) {
        ll s = a[i] + a[j];
        best = min(best, llabs(s - target));
        if (s == target) return 0;
        if (s < target) ++i;
        else --j;
    }
    return best;
}
// [endregion]

// [region distinct-pairs]
// Every pair of values (as values, not positions) that adds up to the target, each listed once (sorted input).
vector<pair<ll, ll>> distinctPairs(const vector<ll>& a, ll target) {
    vector<pair<ll, ll>> out;
    int i = 0, j = (int)a.size() - 1;
    while (i < j) {
        ll s = a[i] + a[j];
        if (s < target) ++i;
        else if (s > target) --j;
        else {
            out.push_back({a[i], a[j]});
            ll left = a[i], right = a[j];
            while (i < j && a[i] == left) ++i;      // skip every copy of the left value
            while (i < j && a[j] == right) --j;     // and of the right value
        }
    }
    return out;
}
// [endregion]

// [region difference-pair]
// Both pointers walk the same way: is there a pair i < j with a[j] - a[i] == d, for d >= 0?
bool hasDifference(const vector<ll>& a, ll d) {
    int i = 0, j = 1, n = (int)a.size();
    while (j < n) {
        if (i == j) { ++j; continue; }
        ll diff = a[j] - a[i];
        if (diff == d) return true;
        if (diff < d) ++j;
        else ++i;
    }
    return false;
}
// [endregion]

int main() {
    vector<ll> shelf = {3, 5, 8, 11, 14, 16, 21, 25};
    for (ll target : {30LL, 31LL}) {
        cout << "Looking for a pair that adds up to " << target << ":\n\n";
        cout << "| step | i | j | a[i] | a[j] | sum | move |\n|---:|---:|---:|---:|---:|---:|---|\n";
        int i = 0, j = (int)shelf.size() - 1, step = 1;
        bool found = false;
        while (i < j) {
            ll s = shelf[i] + shelf[j];
            string mv = s == target ? "found" : s < target ? "i moves right" : "j moves left";
            cout << "| " << step++ << " | " << i << " | " << j << " | " << shelf[i] << " | " << shelf[j] << " | " << s << " | " << mv << " |\n";
            if (s == target) { found = true; break; }
            if (s < target) ++i; else --j;
        }
        cout << "\n" << (found ? "A pair exists." : "The pointers met: no pair.") << "\n\n";
    }
    assert(findPair(shelf, 30) == make_pair(1, 7));
    assert(findPair(shelf, 31) == make_pair(-1, -1));

    vector<ll> raw = {7, 2, 9, 4, 4, 1, 8};
    ll limit = 10;
    vector<ll> sorted = raw;
    sort(sorted.begin(), sorted.end());
    cout << "Sorted values: ";
    for (ll v : sorted) cout << v << " ";
    cout << "\n\n| step | i | j | a[i] + a[j] | pairs added | running total |\n|---:|---:|---:|---:|---:|---:|\n";
    {
        int i = 0, j = (int)sorted.size() - 1, step = 1;
        ll total = 0;
        while (i < j) {
            ll s = sorted[i] + sorted[j];
            if (s <= limit) {
                total += j - i;
                cout << "| " << step++ << " | " << i << " | " << j << " | " << s << " | " << j - i << " | " << total << " |\n";
                ++i;
            } else {
                cout << "| " << step++ << " | " << i << " | " << j << " | " << s << " | 0 | " << total << " |\n";
                --j;
            }
        }
    }
    assert(countPairsAtMost(raw, limit) == 11);
    cout << "\nPairs with a total of at most " << limit << ": " << countPairsAtMost(raw, limit) << "\n\n";

    vector<ll> dup = {1, 2, 2, 3, 4, 4, 4, 5, 6, 6};
    cout << "Value pairs with sum 8 in 1 2 2 3 4 4 4 5 6 6:";
    for (auto& p : distinctPairs(dup, 8)) cout << " (" << p.first << "," << p.second << ")";
    cout << "\n\n";
    auto dp = distinctPairs(dup, 8);
    assert(dp.size() == 3 && dp[0] == make_pair(2LL, 6LL) && dp[1] == make_pair(3LL, 5LL) && dp[2] == make_pair(4LL, 4LL));
    assert(closestPairGap(shelf, 31) == 1 && closestPairGap(shelf, 30) == 0 && closestPairGap(shelf, 100) == 54);
    cout << "Closest total to 31 on the shelf is off by " << closestPairGap(shelf, 31) << ", and to 100 it is off by " << closestPairGap(shelf, 100) << ".\n\n";
    assert(hasDifference(shelf, 13) && !hasDifference(shelf, 1) && hasDifference(shelf, 3));
    cout << "Gap 13 exists: " << hasDifference(shelf, 13) << ", gap 1 exists: " << hasDifference(shelf, 1) << ", gap 3: " << hasDifference(shelf, 3) << ".\n\n";

    mt19937_64 rng(97);
    for (int t = 0; t < 3000; ++t) {
        int n = 1 + rng() % 10;
        vector<ll> a(n);
        for (ll& x : a) x = (ll)(rng() % 21) - 10;
        ll target = (ll)(rng() % 31) - 15;
        vector<ll> s = a;
        sort(s.begin(), s.end());
        bool exists = false;
        ll cnt = 0, gap = LLONG_MAX;
        set<pair<ll, ll>> uniq;
        bool diffEx = false;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) {
                ll sum = s[i] + s[j];
                exists |= sum == target;
                cnt += sum <= target;
                gap = min(gap, llabs(sum - target));
                if (sum == target) uniq.insert({s[i], s[j]});
                diffEx |= s[j] - s[i] == target;
            }
        auto fp = findPair(s, target);
        assert((fp.first >= 0) == exists);
        if (exists) assert(s[fp.first] + s[fp.second] == target && fp.first < fp.second);
        assert(countPairsAtMost(a, target) == cnt);
        if (n >= 2) assert(closestPairGap(s, target) == gap);
        auto dpairs = distinctPairs(s, target);
        set<pair<ll, ll>> got(dpairs.begin(), dpairs.end());
        assert(got == uniq && dpairs.size() == uniq.size());
        if (target >= 0 && n >= 2) assert(hasDifference(s, target) == diffEx);
    }
    cout << "All five routines matched a double loop on 3000 random arrays.\n";
}
