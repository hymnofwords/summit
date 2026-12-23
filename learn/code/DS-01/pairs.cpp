// DS-01.03: counting equal pairs with c * (c - 1) / 2.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region pairs-from-counts]
// A group of c equal items holds c * (c - 1) / 2 pairs. Add that up over all groups.
ll equalPairs(const vector<ll>& a) {
    map<ll, ll> cnt;
    for (ll x : a) ++cnt[x];
    ll pairs = 0;
    for (auto& [value, c] : cnt) pairs += c * (c - 1) / 2;
    return pairs;
}
// [endregion]

// [region pairs-online]
// The same count in one pass: when an item arrives, it forms one new pair with each equal item seen before.
ll equalPairsOnline(const vector<ll>& a) {
    map<ll, ll> seen;
    ll pairs = 0;
    for (ll x : a) pairs += seen[x]++;             // the old count, then add one
    return pairs;
}
// [endregion]

// [region key-of-an-item]
// Pairs i < j with a[j] - a[i] == j - i: the condition says a[i] - i == a[j] - j, so group by that key.
ll sameShiftPairs(const vector<ll>& a) {
    map<ll, ll> seen;
    ll pairs = 0;
    for (int i = 0; i < (int)a.size(); ++i) pairs += seen[a[i] - i]++;
    return pairs;
}
// Pairs whose difference is a multiple of k: the two numbers must have the same remainder modulo k.
ll sameRemainderPairs(const vector<ll>& a, ll k) {
    map<ll, ll> seen;
    ll pairs = 0;
    for (ll x : a) pairs += seen[((x % k) + k) % k]++;     // C++ gives negative remainders: shift them into 0..k-1
    return pairs;
}
// [endregion]

// [region triples-and-complement]
// Triples of equal items: c * (c - 1) * (c - 2) / 6. Pairs of different items: all pairs minus equal pairs.
ll equalTriples(const vector<ll>& a) {
    map<ll, ll> cnt;
    for (ll x : a) ++cnt[x];
    ll triples = 0;
    for (auto& [value, c] : cnt) triples += c * (c - 1) * (c - 2) / 6;
    return triples;
}
ll differentPairs(const vector<ll>& a) {
    ll n = a.size();
    return n * (n - 1) / 2 - equalPairs(a);
}
// [endregion]

int main() {
    vector<ll> a = {4, 7, 4, 4, 9, 7, 1};
    cout << "| value | count c | pairs c(c-1)/2 |\n|---:|---:|---:|\n";
    map<ll, ll> cnt;
    for (ll x : a) ++cnt[x];
    for (auto& [v, c] : cnt) cout << "| " << v << " | " << c << " | " << c * (c - 1) / 2 << " |\n";
    cout << "\nEqual pairs: " << equalPairs(a) << " (online: " << equalPairsOnline(a) << "). Equal triples: " << equalTriples(a) << ". Pairs of different values: " << differentPairs(a) << ".\n\n";
    assert(equalPairs(a) == 4 && equalPairsOnline(a) == 4 && equalTriples(a) == 1 && differentPairs(a) == 17);

    vector<ll> shifted = {5, 6, 2, 8, 4, 9};
    cout << "| i | a[i] | a[i] - i |\n|---:|---:|---:|\n";
    for (int i = 0; i < (int)shifted.size(); ++i) cout << "| " << i << " | " << shifted[i] << " | " << shifted[i] - i << " |\n";
    cout << "\nPairs with a[j] - a[i] = j - i: " << sameShiftPairs(shifted) << ".\n\n";
    assert(sameShiftPairs(shifted) == 4);

    vector<ll> r = {-7, 3, 14, 8, -1, 5};
    cout << "| number | remainder mod 5 |\n|---:|---:|\n";
    for (ll x : r) cout << "| " << x << " | " << ((x % 5) + 5) % 5 << " |\n";
    cout << "\nPairs whose difference is a multiple of 5: " << sameRemainderPairs(r, 5) << ".\n\n";
    assert(sameRemainderPairs(r, 5) == 4);

    // Check all four counts against loops over every pair or triple.
    mt19937_64 rng(9);
    for (int t = 0; t < 800; ++t) {
        int n = rng() % 25;
        vector<ll> b(n);
        for (ll& x : b) x = (ll)(rng() % 9) - 4;
        ll eq = 0, tr = 0, sh = 0, rem = 0;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) {
                if (b[i] == b[j]) ++eq;
                if (b[j] - b[i] == j - i) ++sh;
                if ((b[j] - b[i]) % 3 == 0) ++rem;
                for (int k = j + 1; k < n; ++k)
                    if (b[i] == b[j] && b[j] == b[k]) ++tr;
            }
        assert(equalPairs(b) == eq && equalPairsOnline(b) == eq && equalTriples(b) == tr);
        assert(sameShiftPairs(b) == sh && sameRemainderPairs(b, 3) == rem);
        assert(differentPairs(b) == (ll)n * (n - 1) / 2 - eq);
    }
    cout << "All counts matched a loop over every pair (and triple) on 800 random lists.\n\n";

    ll n = 200000;
    cout << "With n = " << n << " equal items there are " << n * (n - 1) / 2 << " pairs, far above the int limit of 2147483647 (an int would hold "
         << (int)(unsigned)(n * (n - 1) / 2) << ").\n";
    assert(n * (n - 1) / 2 > 2147483647LL);
}
