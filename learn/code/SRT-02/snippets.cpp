#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------- 01 custom comparators
// [region cmp-operator]
// Give a struct its own order once, with operator<, and sort(), set, map and priority_queue all use it.
struct Point {
    int x, y;
    bool operator<(const Point& o) const {                    // const: it must work on const objects
        if (x != o.x) return x < o.x;                         // first by x
        return y < o.y;                                       // then by y
    }
};
// [endregion]

// [region cmp-lambda]
// Or pass a comparator to one call. It gets two elements and answers "does a come strictly before b?".
vector<string> byLengthThenAlphabet(vector<string> v) {
    sort(v.begin(), v.end(), [](const string& a, const string& b) {   // const& so that no string is copied
        if (a.size() != b.size()) return a.size() < b.size();
        return a < b;
    });
    return v;
}
// [endregion]

// [region cmp-tie]
// std::tie builds a tuple of references and compares the fields in turn: the shortest way to write several keys.
// To sort one key downwards, put its negation (or swap the two sides) into the tuple.
struct Item {
    int score, penalty;
    string name;
};
bool itemBefore(const Item& a, const Item& b) {
    return tie(b.score, a.penalty, a.name) < tie(a.score, b.penalty, b.name);   // score: higher first. penalty, name: lower first
}
// [endregion]

// [region cmp-bad-shape]
// WRONG: this is not a strict weak order. For two equal elements it answers true in both directions.
// sort() may then read past the end of the array, loop for ever or crash, and only on some inputs.
bool badBefore(int a, int b) { return a <= b; }
// The fix is one character: use a < b.
// [endregion]

// ---------------------------------------------------------------- 02 stable sort
// [region stable-basic]
// stable_sort keeps the input order of elements that compare equal. sort gives no such promise.
struct Row {
    int key;
    char tag;
};
vector<Row> sortByKeyStable(vector<Row> v) {
    stable_sort(v.begin(), v.end(), [](const Row& a, const Row& b) { return a.key < b.key; });
    return v;
}
// [endregion]

// [region stable-index]
// If you want stability from plain sort, make the ties impossible: add the original position as the last key.
vector<Row> sortByKeyWithIndex(const vector<Row>& v) {
    vector<int> id(v.size());
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int a, int b) {
        if (v[a].key != v[b].key) return v[a].key < v[b].key;
        return a < b;                                         // equal keys: the earlier one first
    });
    vector<Row> out;
    for (int i : id) out.push_back(v[i]);
    return out;
}
// [endregion]

// [region stable-counting]
// Counting sort is stable when the output is filled from the back. Keys are 0..k-1.
vector<Row> countingSort(const vector<Row>& v, int k) {
    vector<int> count(k + 1, 0);
    for (const Row& r : v) ++count[r.key + 1];
    for (int i = 0; i < k; ++i) count[i + 1] += count[i];     // count[key] = number of elements with a smaller key = first place of this key
    vector<Row> out(v.size());
    for (const Row& r : v) out[count[r.key]++] = r;           // scanning forward and filling each key's block from its start keeps the order
    return out;
}
// [endregion]

// ---------------------------------------------------------------- 03 sorting by a derived key
// [region key-index]
// Sort positions, not the data: the comparator looks the key up. The data stays where it is and you keep the original index.
vector<int> orderByKey(const vector<ll>& key) {
    vector<int> id(key.size());
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int i, int j) {
        if (key[i] != key[j]) return key[i] < key[j];
        return i < j;                                         // a tie-break makes the order fully determined
    });
    return id;
}
// [endregion]

// [region key-difference]
// "Give exactly k items to Alice": start with all on Bob and move the k items where a - b is smallest.
ll splitCost(const vector<ll>& a, const vector<ll>& b, int k) {
    vector<ll> d(a.size());
    ll total = 0;
    for (size_t i = 0; i < a.size(); ++i) { d[i] = a[i] - b[i]; total += b[i]; }
    sort(d.begin(), d.end());
    for (int i = 0; i < k; ++i) total += d[i];
    return total;
}
// [endregion]

// [region key-fraction]
// Compare p/q with r/s for positive q and s without dividing: p/q < r/s exactly when p*s < r*q.
// With p, q, r, s up to 10^9 each product is below 10^18 and fits in long long.
bool fractionLess(ll p, ll q, ll r, ll s) { return p * s < r * q; }
// [endregion]

// ---------------------------------------------------------------- 04 coordinate compression
// [region compress-basic]
// Sort, remove duplicates, and replace each value by its place in the sorted list.
vector<int> compressValues(const vector<ll>& a, vector<ll>& sortedUnique) {
    sortedUnique = a;
    sort(sortedUnique.begin(), sortedUnique.end());
    sortedUnique.erase(unique(sortedUnique.begin(), sortedUnique.end()), sortedUnique.end());
    vector<int> id(a.size());
    for (size_t i = 0; i < a.size(); ++i)
        id[i] = lower_bound(sortedUnique.begin(), sortedUnique.end(), a[i]) - sortedUnique.begin();   // 0-based rank
    return id;
}
// [endregion]

// [region compress-class]
// The same idea as a small helper you can reuse. id(x) is the place of x, value(i) goes back.
struct Compressor {
    vector<ll> xs;
    void add(ll x) { xs.push_back(x); }
    void build() { sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end()); }
    int id(ll x) const { return lower_bound(xs.begin(), xs.end(), x) - xs.begin(); }
    ll value(int i) const { return xs[i]; }
    int size() const { return (int)xs.size(); }
};
// [endregion]

// [region compress-diff]
// Difference array over compressed places: how many segments [l, r) cover each stretch between neighbouring ends.
vector<int> coverCounts(const vector<pair<ll, ll>>& seg, Compressor& c) {
    for (auto [l, r] : seg) { c.add(l); c.add(r); }
    c.build();
    vector<int> diff(c.size() + 1, 0);
    for (auto [l, r] : seg) { ++diff[c.id(l)]; --diff[c.id(r)]; }
    vector<int> cover(c.size());                              // cover[i] = count on [xs[i], xs[i+1])
    int run = 0;
    for (int i = 0; i < c.size(); ++i) { run += diff[i]; cover[i] = run; }
    return cover;
}
// [endregion]

// ---------------------------------------------------------------- 05 sweep line
// [region sweep-events]
// Two events per interval. The sort key is (time, type): at the same time, what must come first depends on the problem.
// Here intervals are half-open [l, r), so an end at time t frees the place before a start at time t takes it.
struct Ev {
    ll time;
    int type;                                                 // -1 = leaves, +1 = arrives
};
vector<Ev> makeEvents(const vector<pair<ll, ll>>& iv) {
    vector<Ev> ev;
    for (auto [l, r] : iv) { ev.push_back({l, +1}); ev.push_back({r, -1}); }
    sort(ev.begin(), ev.end(), [](const Ev& a, const Ev& b) {
        if (a.time != b.time) return a.time < b.time;
        return a.type < b.type;                               // -1 before +1
    });
    return ev;
}
// [endregion]

// [region sweep-counter]
// Walk the events with a counter. The counter is the number of intervals alive just after the event.
int mostAtOnce(const vector<pair<ll, ll>>& iv) {
    int cur = 0, best = 0;
    for (const Ev& e : makeEvents(iv)) {
        cur += e.type;
        best = max(best, cur);
    }
    return best;
}
// [endregion]

// [region sweep-union]
// The total length covered by the union of intervals: sort by start and keep one growing block.
ll unionLength(vector<pair<ll, ll>> iv) {
    sort(iv.begin(), iv.end());
    ll total = 0, blockStart = 0, blockEnd = 0;
    bool open = false;
    for (auto [l, r] : iv) {
        if (!open || l > blockEnd) {                          // a gap: close the old block and start a new one
            if (open) total += blockEnd - blockStart;
            blockStart = l;
            blockEnd = r;
            open = true;
        } else {
            blockEnd = max(blockEnd, r);
        }
    }
    if (open) total += blockEnd - blockStart;
    return total;
}
// [endregion]

// ---------------------------------------------------------------- 06 scheduling events
// [region sched-earliest-end]
// Choose as many pairwise disjoint events as possible: sort by end, take an event whenever it starts after the last chosen one ended.
int maxDisjoint(vector<pair<int, int>> ev) {                  // (start, end), events may touch: end == next start is allowed
    sort(ev.begin(), ev.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
    int count = 0, lastEnd = INT_MIN;
    for (auto [s, e] : ev) {
        if (s >= lastEnd) { ++count; lastEnd = e; }
    }
    return count;
}
// [endregion]

// [region sched-other-orders]
// Two tempting orders that fail. Same loop, different sort key.
int greedyByStart(vector<pair<int, int>> ev) {
    sort(ev.begin(), ev.end());
    int count = 0, lastEnd = INT_MIN;
    for (auto [s, e] : ev) if (s >= lastEnd) { ++count; lastEnd = e; }
    return count;
}
int greedyByLength(vector<pair<int, int>> ev) {
    sort(ev.begin(), ev.end(), [](const auto& a, const auto& b) { return a.second - a.first < b.second - b.first; });
    int count = 0, lastEnd = INT_MIN;
    for (auto [s, e] : ev) if (s >= lastEnd) { ++count; lastEnd = e; }
    return count;
}
// [endregion]

// ---------------------------------------------------------------- 07 tasks and deadlines
// [region tasks-by-duration]
// Tasks (duration, deadline). Each earns deadline - finishing time (it may be negative). Sort by duration, shortest first.
ll bestScore(vector<pair<ll, ll>> tasks) {
    sort(tasks.begin(), tasks.end());                         // by duration; the deadline only breaks ties and does not matter
    ll time = 0, score = 0;
    for (auto [dur, dl] : tasks) {
        time += dur;
        score += dl - time;
    }
    return score;
}
// [endregion]

// [region tasks-swap-gain]
// Why: if a longer task X (a minutes) stands right before a shorter task Y (b minutes), swapping them
// lowers X's score by b and raises Y's score by a. The total changes by a - b > 0.
ll swapGain(ll a, ll b) { return a - b; }
// [endregion]

// [region tasks-smith]
// With weights, the same exchange argument gives: order by t / w, smallest first, compared as t1 * w2 < t2 * w1.
ll weightedCost(vector<pair<ll, ll>> jobs) {                  // (time, weight)
    sort(jobs.begin(), jobs.end(), [](const auto& x, const auto& y) { return x.first * y.second < y.first * x.second; });
    ll time = 0, cost = 0;
    for (auto [t, w] : jobs) { time += t; cost += w * time; }
    return cost;
}
// [endregion]

int main() {
    // 01
    vector<Point> pts = {{3, 1}, {1, 9}, {3, 0}, {1, 2}};
    sort(pts.begin(), pts.end());
    assert(pts[0].x == 1 && pts[0].y == 2 && pts[3].x == 3 && pts[3].y == 1);
    assert((byLengthThenAlphabet({"pear", "fig", "apple", "kiwi", "date"}) == vector<string>{"fig", "date", "kiwi", "pear", "apple"}));
    vector<Item> items = {{5, 10, "b"}, {7, 30, "c"}, {5, 10, "a"}, {5, 4, "d"}};
    sort(items.begin(), items.end(), itemBefore);
    assert(items[0].name == "c" && items[1].name == "d" && items[2].name == "a" && items[3].name == "b");
    assert(badBefore(2, 2));                                   // true both ways: the sign of the bug
    // 02
    vector<Row> rows = {{2, 'a'}, {1, 'b'}, {2, 'c'}, {1, 'd'}, {2, 'e'}};
    auto st = sortByKeyStable(rows);
    string tags;
    for (auto& r : st) tags += r.tag;
    assert(tags == "bdace");
    tags.clear();
    for (auto& r : sortByKeyWithIndex(rows)) tags += r.tag;
    assert(tags == "bdace");
    tags.clear();
    for (auto& r : countingSort(rows, 3)) tags += r.tag;
    assert(tags == "bdace");
    // 03
    assert((orderByKey({5, 3, 5, 1}) == vector<int>{3, 1, 0, 2}));
    assert(splitCost({1, 9, 4}, {5, 2, 4}, 1) == 5 + 2 + 4 - 4);   // moving chore 0 saves 4
    assert(fractionLess(1, 3, 2, 5) && !fractionLess(2, 5, 1, 3) && !fractionLess(1, 2, 2, 4));
    // 04
    vector<ll> a = {50, 10, 50, 1000000000000LL, 10};
    vector<ll> su;
    assert((compressValues(a, su) == vector<int>{1, 0, 1, 2, 0}) && su.size() == 3);
    Compressor c;
    vector<pair<ll, ll>> seg = {{0, 5}, {3, 8}, {3, 5}};
    auto cover = coverCounts(seg, c);                          // ends 0 3 5 8
    assert((cover == vector<int>{1, 3, 1, 0}) && c.value(2) == 5 && c.id(8) == 3);
    // 05
    vector<pair<ll, ll>> iv = {{10, 15}, {6, 12}, {14, 16}, {5, 13}};
    assert(mostAtOnce(iv) == 3);
    assert(mostAtOnce({{1, 3}, {3, 5}}) == 1);                 // half-open: touching intervals do not overlap
    assert(unionLength(iv) == 11 && unionLength({{1, 2}, {5, 6}, {5, 9}}) == 5);
    // 06
    vector<pair<int, int>> ev = {{1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 9}, {5, 9}, {6, 10}, {8, 11}};
    assert(maxDisjoint(ev) == 3);
    assert(greedyByLength({{0, 4}, {3, 5}, {4, 8}}) == 1 && maxDisjoint({{0, 4}, {3, 5}, {4, 8}}) == 2);   // the short middle event blocks both long ones
    assert(greedyByStart({{0, 10}, {1, 2}, {3, 4}}) == 1 && maxDisjoint({{0, 10}, {1, 2}, {3, 4}}) == 2);
    // 07
    assert(bestScore({{4, 2}, {3, 10}, {2, 8}, {4, 15}}) == 6);
    assert(swapGain(5, 2) == 3);
    assert(weightedCost({{3, 1}, {1, 3}}) == 7);                // job (1,3) first: 3*1 + 1*4
    puts("snippets ok");
}
