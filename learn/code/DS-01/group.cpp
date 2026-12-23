// DS-01.04: grouping items by a key.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region group-by-key]
// Put the position of every item into the list of its key. A map keeps the groups ordered by key.
template <class Key>
map<Key, vector<int>> groupBy(const vector<Key>& keys) {
    map<Key, vector<int>> groups;
    for (int i = 0; i < (int)keys.size(); ++i) groups[keys[i]].push_back(i);
    return groups;
}
// [endregion]

// [region word-key]
// Two words are anagrams exactly when their sorted letters are equal: the sorted word is the canonical key.
string anagramKey(string w) {
    sort(w.begin(), w.end());
    return w;
}
// [endregion]

// [region fraction-key]
// The fractions p/q and 3p/3q are equal. Divide by the gcd and make the denominator positive.
pair<ll, ll> fractionKey(ll p, ll q) {
    if (q < 0) { p = -p; q = -q; }
    ll g = std::gcd(llabs(p), q);                  // gcd(0, q) = q, so zero becomes 0/1
    return {p / g, q / g};
}
// [endregion]

// [region per-group-summary]
// One pass, one small record per key: how many items, their sum, their largest value, and where each key first appeared.
struct Stats { ll count = 0, sum = 0, best = LLONG_MIN; int first = -1; };
map<string, Stats> summarise(const vector<string>& keys, const vector<ll>& values) {
    map<string, Stats> s;
    for (int i = 0; i < (int)keys.size(); ++i) {
        Stats& st = s[keys[i]];
        if (st.count == 0) st.first = i;
        ++st.count;
        st.sum += values[i];
        st.best = max(st.best, values[i]);
    }
    return s;
}
// [endregion]

// [region pair-key]
// A key can be a pair. Points on the same ray from the origin share the direction (x / g, y / g).
map<pair<int, int>, int> directionCounts(const vector<pair<int, int>>& pts) {
    map<pair<int, int>, int> cnt;
    for (auto [x, y] : pts) {
        int g = std::gcd(abs(x), abs(y));
        ++cnt[{x / g, y / g}];
    }
    return cnt;
}
// [endregion]

int main() {
    vector<string> words = {"listen", "google", "silent", "gogole", "enlist", "cat", "act", "tac", "dog"};
    vector<string> keys;
    for (auto& w : words) keys.push_back(anagramKey(w));
    auto groups = groupBy(keys);
    cout << "| key | words in the group |\n|---|---|\n";
    size_t largest = 0;
    for (auto& [k, idx] : groups) {
        cout << "| " << k << " | ";
        for (size_t t = 0; t < idx.size(); ++t) cout << (t ? ", " : "") << words[idx[t]];
        cout << " |\n";
        largest = max(largest, idx.size());
    }
    cout << "\n" << groups.size() << " groups, the largest has " << largest << " words.\n\n";
    assert(groups.size() == 4 && largest == 3);
    assert(groups["act"].size() == 3 && groups["eilnst"].size() == 3 && groups["eggloo"].size() == 2);

    cout << "| p | q | key |\n|---:|---:|---|\n";
    vector<pair<ll, ll>> fr = {{1, 2}, {2, 4}, {-3, -6}, {3, -6}, {0, 5}, {0, -9}, {6, 9}, {2, 3}};
    for (auto [p, q] : fr) {
        auto k = fractionKey(p, q);
        cout << "| " << p << " | " << q << " | " << k.first << "/" << k.second << " |\n";
    }
    assert(fractionKey(1, 2) == fractionKey(-3, -6) && fractionKey(3, -6) == make_pair(-1LL, 2LL));
    assert(fractionKey(0, 5) == fractionKey(0, -9) && fractionKey(6, 9) == fractionKey(2, 3));
    assert(fractionKey(1, 2) != fractionKey(3, -6));
    set<pair<ll, ll>> distinctKeys;
    for (auto [p, q] : fr) distinctKeys.insert(fractionKey(p, q));
    cout << "\nThe eight fractions fall into " << distinctKeys.size() << " groups.\n\n";
    assert(distinctKeys.size() == 4);

    // Cross-multiplication check: p1 * q2 == p2 * q1 exactly when the keys agree.
    mt19937_64 rng(77);
    for (int t = 0; t < 3000; ++t) {
        ll p1 = (ll)(rng() % 41) - 20, q1 = (ll)(rng() % 20) + 1, p2 = (ll)(rng() % 41) - 20, q2 = (ll)(rng() % 20) + 1;
        if (rng() % 2) { p1 = -p1; q1 = -q1; }
        assert((p1 * q2 == p2 * q1) == (fractionKey(p1, q1) == fractionKey(p2, q2)));
    }

    vector<string> teams = {"red", "blue", "red", "green", "blue", "red"};
    vector<ll> score = {5, 3, 9, 2, 8, 1};
    auto st = summarise(teams, score);
    cout << "| team | items | sum | largest | first seen at |\n|---|---:|---:|---:|---:|\n";
    for (auto& [k, s] : st) cout << "| " << k << " | " << s.count << " | " << s.sum << " | " << s.best << " | " << s.first << " |\n";
    cout << "\n";
    assert(st["red"].count == 3 && st["red"].sum == 15 && st["red"].best == 9 && st["red"].first == 0);
    assert(st["blue"].best == 8 && st["blue"].first == 1 && st["green"].sum == 2);

    vector<pair<int, int>> pts = {{1, 1}, {2, 2}, {3, 3}, {1, 3}, {2, 2}, {5, 1}, {-4, -4}};
    auto dc = directionCounts(pts);
    cout << "| direction | points on that ray |\n|---|---:|\n";
    for (auto& [k, c] : dc) cout << "| (" << k.first << ", " << k.second << ") | " << c << " |\n";
    cout << "\n";
    assert(dc[make_pair(1, 1)] == 4 && dc[make_pair(-1, -1)] == 1 && dc.size() == 4);

    // Grouping through a map and through sorting give the same groups on random data.
    for (int t = 0; t < 500; ++t) {
        int n = 1 + rng() % 25;
        vector<string> w(n);
        for (auto& s : w) {
            int len = 1 + rng() % 4;
            for (int i = 0; i < len; ++i) s += char('a' + rng() % 3);
        }
        vector<string> k;
        for (auto& s : w) k.push_back(anagramKey(s));
        auto g = groupBy(k);
        vector<string> sorted = k;
        sort(sorted.begin(), sorted.end());
        int groupsBySort = n ? 1 : 0;
        for (int i = 1; i < n; ++i) groupsBySort += sorted[i] != sorted[i - 1];
        assert((int)g.size() == groupsBySort);
        int total = 0;
        for (auto& [key, idx] : g) total += idx.size();
        assert(total == n);
    }
    cout << "Grouping with a map and by sorting the keys agreed on 500 random lists of words.\n";
}
