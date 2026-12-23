// DS-01.02: map and unordered_map for values too big for an array.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region count-with-map]
// Count how many times each key appears. Works for any key type that can be compared (map) or hashed (unordered_map).
template <class Key>
map<Key, int> countKeys(const vector<Key>& a) {
    map<Key, int> cnt;
    for (const Key& x : a) ++cnt[x];              // a missing key is created with value 0 first, then incremented
    return cnt;
}
// [endregion]

// [region lookup-without-insert]
// Asking operator[] about a missing key adds it. count() and find() only look.
int howMany(const map<ll, int>& cnt, ll key) {
    auto it = cnt.find(key);
    return it == cnt.end() ? 0 : it->second;
}
int howManyBad(map<ll, int>& cnt, ll key) {
    return cnt[key];                               // correct answer, but the map grows by one entry when key is absent
}
// [endregion]

// [region ordered-walk]
// A map keeps its keys sorted, so a walk visits them in increasing order, and the first or last entry is the min or max.
vector<pair<ll, int>> sortedEntries(const map<ll, int>& cnt) {
    return vector<pair<ll, int>>(cnt.begin(), cnt.end());
}
// How many elements have a key at most x? Walk from the smallest key and stop after x.
ll elementsAtMost(const map<ll, int>& cnt, ll x) {
    ll total = 0;
    for (auto it = cnt.begin(); it != cnt.end() && it->first <= x; ++it) total += it->second;
    return total;
}
// [endregion]

// [region compress]
// Replace big values by their rank 0, 1, 2, ... so that an ordinary array can count them.
struct Compressed {
    vector<ll> values;                             // sorted, no repeats
    vector<int> rank;                              // rank[i] = position of a[i] in values
};
Compressed compress(const vector<ll>& a) {
    Compressed c;
    c.values = a;
    sort(c.values.begin(), c.values.end());
    c.values.erase(unique(c.values.begin(), c.values.end()), c.values.end());
    for (ll x : a) c.rank.push_back(lower_bound(c.values.begin(), c.values.end(), x) - c.values.begin());
    return c;
}
// [endregion]

// [region hash-count]
// The hashed version: expected O(1) per step, no sorted order, and reserve() avoids rehashing.
unordered_map<ll, int> hashCount(const vector<ll>& a) {
    unordered_map<ll, int> cnt;
    cnt.reserve(a.size() * 2);
    for (ll x : a) ++cnt[x];
    return cnt;
}
// [endregion]

int main() {
    vector<string> words = {"pear", "fig", "apple", "fig", "kiwi", "pear", "fig"};
    map<string, int> wc = countKeys(words);
    cout << "| word | count |\n|---|---:|\n";
    for (auto& [w, c] : wc) cout << "| " << w << " | " << c << " |\n";
    assert(wc["fig"] == 3 && wc["pear"] == 2 && wc.size() == 4);
    cout << "\n";

    vector<ll> ids = {4000000000000LL, 17, 4000000000000LL, 999999999999999999LL, 17, 4000000000000LL, 5};
    map<ll, int> cnt = countKeys(ids);
    cout << "| id | count |\n|---:|---:|\n";
    for (auto [k, c] : sortedEntries(cnt)) cout << "| " << k << " | " << c << " |\n";
    assert(cnt.size() == 4 && howMany(cnt, 4000000000000LL) == 3 && howMany(cnt, 18) == 0);
    cout << "\n";

    size_t before = cnt.size();
    for (ll q : {1LL, 2LL, 3LL, 17LL}) howMany(cnt, q);
    size_t afterFind = cnt.size();
    for (ll q : {1LL, 2LL, 3LL, 17LL}) howManyBad(cnt, q);
    size_t afterBracket = cnt.size();
    cout << "Entries before the queries: " << before << ". After four queries with find: " << afterFind << ". After the same four with operator[]: " << afterBracket << ".\n\n";
    assert(before == 4 && afterFind == 4 && afterBracket == 7);

    cnt = countKeys(ids);
    assert(elementsAtMost(cnt, 16) == 1 && elementsAtMost(cnt, 17) == 3 && elementsAtMost(cnt, 4000000000000LL) == 6);
    assert(cnt.begin()->first == 5 && cnt.rbegin()->first == 999999999999999999LL);

    Compressed c = compress(ids);
    cout << "| position | value | rank |\n|---:|---:|---:|\n";
    for (size_t i = 0; i < ids.size(); ++i) cout << "| " << i << " | " << ids[i] << " | " << c.rank[i] << " |\n";
    assert(c.values.size() == 4 && c.rank[0] == 2 && c.rank[3] == 3 && c.rank[6] == 0);
    vector<int> arr(c.values.size(), 0);
    for (int r : c.rank) ++arr[r];
    for (size_t r = 0; r < arr.size(); ++r) assert(arr[r] == cnt[c.values[r]]);
    cout << "\n";

    // map, unordered_map and compression agree on random data.
    mt19937_64 rng(5);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 40;
        vector<ll> a(n);
        for (ll& x : a) x = (ll)(rng() % 15) * 1000000000000LL - 3000000000000LL;
        map<ll, int> m = countKeys(a);
        unordered_map<ll, int> h = hashCount(a);
        Compressed cc = compress(a);
        vector<int> arr2(cc.values.size(), 0);
        for (int r : cc.rank) ++arr2[r];
        assert(m.size() == h.size() && m.size() == cc.values.size());
        for (auto& [k, v] : m) {
            assert(h.at(k) == v);
            assert(arr2[lower_bound(cc.values.begin(), cc.values.end(), k) - cc.values.begin()] == v);
        }
    }
    cout << "map, unordered_map and compression gave the same counts on 300 random lists.\n\n";

    // Cost: array slots versus entries.
    ll range = 2000000000000000000LL;
    cout << "Values up to 10^18 would need an array of " << range / 2 << " slots; the map above holds " << cnt.size() << " entries.\n";
}
