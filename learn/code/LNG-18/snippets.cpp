#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
typedef long long ll;

// [region set-ceil-floor]
// ceil: the smallest element >= x.  floor: the largest element <= x.  Both return false if there is none.
bool ceilOf(const set<int>& s, int x, int& out) {
    auto it = s.lower_bound(x);                // first element that is not smaller than x
    if (it == s.end()) return false;           // every element is smaller than x
    out = *it;
    return true;
}
bool floorOf(const set<int>& s, int x, int& out) {
    auto it = s.upper_bound(x);                // first element that is larger than x
    if (it == s.begin()) return false;         // every element is larger than x
    out = *prev(it);                           // the one just before it is the largest <= x
    return true;
}
// [endregion]

// [region set-strict]
// strictly larger / strictly smaller than x
bool aboveOf(const set<int>& s, int x, int& out) {
    auto it = s.upper_bound(x);
    if (it == s.end()) return false;
    out = *it;
    return true;
}
bool belowOf(const set<int>& s, int x, int& out) {
    auto it = s.lower_bound(x);
    if (it == s.begin()) return false;
    out = *prev(it);
    return true;
}
// [endregion]

// [region set-nearest]
// The element of the set closest to x (ties go to the smaller). The set must not be empty.
int nearestTo(const set<int>& s, int x) {
    auto hi = s.lower_bound(x);
    if (hi == s.end()) return *prev(hi);       // nothing at or above x
    if (hi == s.begin()) return *hi;           // nothing below x
    int lo = *prev(hi);
    return (x - lo <= *hi - x) ? lo : *hi;
}
// [endregion]

// [region set-wrong-lower]
// std::lower_bound on a set walks the iterators one step at a time: O(n), not O(log n). Do not write this.
int slowCeil(const set<int>& s, int x) {
    auto it = std::lower_bound(s.begin(), s.end(), x);     // compiles, gives the right answer, but is slow
    return it == s.end() ? -1 : *it;
}
// [endregion]

// [region ms-erase]
// A multiset keeps equal values side by side. erase(value) removes ALL of them; erase(iterator) removes one.
bool takeOne(multiset<int>& s, int x) {
    auto it = s.find(x);                       // some copy of x, or end()
    if (it == s.end()) return false;
    s.erase(it);                               // exactly one element
    return true;
}
int takeAll(multiset<int>& s, int x) { return (int)s.erase(x); }     // returns how many were removed
// [endregion]

// [region ms-count]
// count(x) walks every copy. To count copies fast, use the distance between two bounds only on a sorted vector.
int copiesSlow(const multiset<int>& s, int x) { return (int)s.count(x); }              // O(log n + copies)
int copiesSorted(const vector<int>& sorted, int x) {                                   // O(log n)
    return (int)(upper_bound(sorted.begin(), sorted.end(), x) - lower_bound(sorted.begin(), sorted.end(), x));
}
// [endregion]

// [region ms-ends]
// The smallest and the largest value of a multiset, and removing them.
int popSmallest(multiset<int>& s) {
    int v = *s.begin();
    s.erase(s.begin());
    return v;
}
int popLargest(multiset<int>& s) {
    auto it = prev(s.end());                   // end() is one past the last element
    int v = *it;
    s.erase(it);
    return v;
}
// [endregion]

// [region pair-key]
// A pair already knows how to compare: first by .first, then by .second.
map<pair<int, int>, int> countCells(const vector<pair<int, int>>& points) {
    map<pair<int, int>, int> cnt;
    for (auto p : points) ++cnt[p];            // a new key starts at 0
    return cnt;
}
// [endregion]

// [region struct-key]
// A struct needs operator< (the map only ever asks "is a smaller than b?").
struct Date {
    int year, month, day;
    bool operator<(const Date& o) const {
        if (year != o.year) return year < o.year;
        if (month != o.month) return month < o.month;
        return day < o.day;
    }
};
// the same order in one line, with tie(): compares the tuples element by element
struct Date2 {
    int year, month, day;
    bool operator<(const Date2& o) const { return tie(year, month, day) < tie(o.year, o.month, o.day); }
};
// C++20: let the compiler write all the comparisons
struct Date3 {
    int year, month, day;
    auto operator<=>(const Date3&) const = default;
};
// [endregion]

// [region map-index-trap]
// operator[] creates the key if it is missing. Looking something up must not change the map.
int lookupWrong(map<string, int>& m, const string& k) { return m[k]; }              // adds k with value 0
int lookupRight(const map<string, int>& m, const string& k) {
    auto it = m.find(k);
    return it == m.end() ? -1 : it->second;                                        // m is const: nothing can be added
}
// [endregion]

// [region map-erase-loop]
// Erase while walking: erase returns the next iterator, so use it instead of ++it.
void dropSmall(map<int, int>& m, int limit) {
    for (auto it = m.begin(); it != m.end();) {
        if (it->second < limit) it = m.erase(it);
        else ++it;
    }
}
// [endregion]

// [region prev-next]
// Neighbours of a position in a set, with the checks that keep begin() and end() safe.
struct Around {
    bool hasLow = false, hasHigh = false;
    int low = 0, high = 0;
};
Around around(const set<int>& s, int x) {      // the largest element < x and the smallest element > x
    Around r;
    auto hi = s.upper_bound(x);
    if (hi != s.end()) { r.hasHigh = true; r.high = *hi; }
    auto lo = s.lower_bound(x);
    if (lo != s.begin()) { r.hasLow = true; r.low = *prev(lo); }
    return r;
}
// [endregion]

// [region iter-distance]
// next() and prev() with a count walk step by step: O(count) on a set.
int kthSmallestSlow(const set<int>& s, int k) { return *next(s.begin(), k); }        // k from 0, k < size
int rankSlow(const set<int>& s, int x) { return (int)distance(s.begin(), s.lower_bound(x)); }   // O(n)!
// [endregion]

// [region pq-min]
// priority_queue is a max-heap. greater<> turns it into a min-heap.
int smallestTwoSum(vector<int> a) {            // take the two smallest, put their sum back, repeat; return the total cost
    priority_queue<int, vector<int>, greater<int>> pq(a.begin(), a.end());
    int cost = 0;
    while (pq.size() > 1) {
        int x = pq.top(); pq.pop();
        int y = pq.top(); pq.pop();
        cost += x + y;
        pq.push(x + y);
    }
    return cost;
}
// [endregion]

// [region pq-pair]
// A pair compares first by .first, then by .second, so a (distance, node) pair puts the smaller distance on top.
typedef pair<ll, int> DistNode;
int closestNode(const vector<ll>& dist) {
    priority_queue<DistNode, vector<DistNode>, greater<DistNode>> pq;
    for (int i = 0; i < (int)dist.size(); ++i) pq.push({dist[i], i});
    return pq.top().second;                     // equal distances: the smaller index comes first
}
// [endregion]

// [region pq-struct]
// A comparator is a "less than" for the heap: it says "a is lower priority than b".
struct Task {
    int priority, arrival;
    string name;
};
struct TaskLess {
    bool operator()(const Task& a, const Task& b) const {
        if (a.priority != b.priority) return a.priority < b.priority;       // higher priority number on top
        return a.arrival > b.arrival;                                        // among equals, the earlier arrival on top
    }
};
string firstTask(const vector<Task>& tasks) {
    priority_queue<Task, vector<Task>, TaskLess> pq(tasks.begin(), tasks.end());
    return pq.top().name;
}
// [endregion]

// [region pq-lambda]
// A lambda works too, but its type must be passed to the template with decltype.
string firstTaskLambda(const vector<Task>& tasks) {
    auto cmp = [](const Task& a, const Task& b) {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.arrival > b.arrival;
    };
    priority_queue<Task, vector<Task>, decltype(cmp)> pq(cmp);
    for (const Task& t : tasks) pq.push(t);
    return pq.top().name;
}
// [endregion]

// [region pq-lazy]
// A heap cannot remove an arbitrary element. "Lazy deletion": mark the old entry stale and skip it when it surfaces.
int smallestLive(priority_queue<int, vector<int>, greater<int>>& pq, unordered_map<int, int>& dead) {
    while (!pq.empty() && dead[pq.top()] > 0) {  // the top was deleted earlier: discard it now
        --dead[pq.top()];
        pq.pop();
    }
    return pq.empty() ? -1 : pq.top();
}
// [endregion]

// [region splitmix]
// A hash function that does not let anyone aim at it: the start value changes every run.
struct SplitMix64 {
    static unsigned long long mix(unsigned long long x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(unsigned long long x) const {
        static const unsigned long long start = chrono::steady_clock::now().time_since_epoch().count();
        return (size_t)mix(x + start);
    }
};
// [endregion]

// [region hash-pair]
// A pair has no default hash. Combine the two halves into one 64-bit number, then mix.
struct PairHash {
    size_t operator()(const pair<int, int>& p) const {
        unsigned long long packed = ((unsigned long long)(unsigned)p.first << 32) | (unsigned)p.second;
        return (size_t)SplitMix64::mix(packed);
    }
};
// [endregion]

// [region hash-setup]
// Fewer rehashes and shorter chains: reserve the size up front, and keep the load factor low.
template <class Map> void prepare(Map& m, size_t expected) {
    m.max_load_factor(0.5f);
    m.reserve(expected);
}
// [endregion]

// [region compress]
// Replace each value by its rank among the distinct values: the smallest becomes 0, the next 1, and so on.
vector<int> compressValues(const vector<int>& a, vector<int>& distinctSorted) {
    distinctSorted = a;
    sort(distinctSorted.begin(), distinctSorted.end());
    distinctSorted.erase(unique(distinctSorted.begin(), distinctSorted.end()), distinctSorted.end());
    vector<int> rank(a.size());
    for (size_t i = 0; i < a.size(); ++i)
        rank[i] = (int)(lower_bound(distinctSorted.begin(), distinctSorted.end(), a[i]) - distinctSorted.begin());
    return rank;
}
// [endregion]

// [region compress-both]
// Two arrays that must share one numbering: put all their values in the same list first.
pair<vector<int>, vector<int>> compressTogether(const vector<int>& a, const vector<int>& b) {
    vector<int> all = a;
    all.insert(all.end(), b.begin(), b.end());
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    auto id = [&](int v) { return (int)(lower_bound(all.begin(), all.end(), v) - all.begin()); };
    vector<int> ra, rb;
    for (int v : a) ra.push_back(id(v));
    for (int v : b) rb.push_back(id(v));
    return {ra, rb};
}
// [endregion]

// [region compress-intervals]
// Intervals [l, r): only the endpoints matter. Compress them, then work on a small array.
vector<int> endpointsOf(const vector<pair<int, int>>& iv) {
    vector<int> pts;
    for (auto [l, r] : iv) { pts.push_back(l); pts.push_back(r); }
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    return pts;
}
// [endregion]

// [region pbds-order]
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> OrderSet;
int kthOf(const OrderSet& s, int k) { return *s.find_by_order(k); }          // k from 0
int below(const OrderSet& s, int x) { return (int)s.order_of_key(x); }       // how many are < x
// [endregion]

// [region pbds-multi]
// pb_ds sets hold distinct keys. To keep duplicates, make every key unique with a serial number.
typedef tree<pair<int, int>, null_type, less<pair<int, int>>, rb_tree_tag, tree_order_statistics_node_update> OrderMulti;
void addCopy(OrderMulti& s, int value, int& serial) { s.insert({value, serial++}); }
int countBelow(const OrderMulti& s, int x) { return (int)s.order_of_key({x, INT_MIN}); }    // copies of values < x
// [endregion]

// [region emplace-vec]
struct Segment {
    int from, to;
    Segment(int f, int t) : from(f), to(t) {}
};
void fillSegments(vector<Segment>& v) {
    v.push_back(Segment(1, 2));                // builds a Segment, then moves it in
    v.emplace_back(3, 4);                      // builds the Segment in place from (3, 4)
}
// [endregion]

// [region emplace-pair]
void fillPairs(vector<pair<int, string>>& v) {
    v.push_back({1, "one"});                   // braces build a pair, then it is moved in
    v.emplace_back(2, "two");                  // the pair is built in place
}
// [endregion]

// [region emplace-map]
// For a map: emplace may build a node and throw it away; try_emplace builds nothing if the key is there.
void countWords(map<string, int>& m, const string& w) {
    auto [it, fresh] = m.try_emplace(w, 0);    // inserts (w, 0) only if w is missing
    (void)fresh;
    ++it->second;
}
void setLatest(map<string, int>& m, const string& w, int v) { m.insert_or_assign(w, v); }   // always stores v
// [endregion]

int main() {
    // set bounds
    set<int> s = {10, 20, 30, 40};
    int out = -1;
    assert(ceilOf(s, 25, out) && out == 30);
    assert(ceilOf(s, 20, out) && out == 20);
    assert(!ceilOf(s, 41, out));
    assert(floorOf(s, 25, out) && out == 20);
    assert(floorOf(s, 20, out) && out == 20);
    assert(!floorOf(s, 9, out));
    assert(aboveOf(s, 20, out) && out == 30);
    assert(!aboveOf(s, 40, out));
    assert(belowOf(s, 20, out) && out == 10);
    assert(!belowOf(s, 10, out));
    assert(nearestTo(s, 24) == 20 && nearestTo(s, 25) == 20 && nearestTo(s, 26) == 30);
    assert(nearestTo(s, -100) == 10 && nearestTo(s, 100) == 40);
    assert(slowCeil(s, 25) == 30 && slowCeil(s, 99) == -1);

    // multiset
    multiset<int> ms = {5, 5, 5, 7};
    assert(takeOne(ms, 5) && ms.count(5) == 2);
    assert(!takeOne(ms, 6));
    assert(takeAll(ms, 5) == 2 && ms.count(5) == 0 && ms.size() == 1);
    multiset<int> ms2 = {3, 1, 4, 1, 5};
    assert(copiesSlow(ms2, 1) == 2);
    vector<int> sortedv = {1, 1, 3, 4, 5};
    assert(copiesSorted(sortedv, 1) == 2 && copiesSorted(sortedv, 2) == 0);
    assert(popSmallest(ms2) == 1 && popLargest(ms2) == 5 && ms2.size() == 3);

    // maps
    auto cells = countCells({{1, 2}, {1, 2}, {0, 5}});
    assert((cells.size() == 2 && cells[{1, 2}] == 2 && cells.begin()->first == make_pair(0, 5)));
    map<Date, int> dates;
    dates[{2026, 12, 20}] = 1;
    dates[{2026, 1, 31}] = 2;
    assert(dates.begin()->first.month == 1);
    map<Date2, int> dates2;
    dates2[{2026, 12, 20}] = 1;
    dates2[{2025, 12, 31}] = 2;
    assert(dates2.begin()->first.year == 2025);
    map<Date3, int> dates3;
    dates3[{2026, 12, 20}] = 1;
    dates3[{2026, 12, 19}] = 2;
    assert(dates3.begin()->first.day == 19);
    map<string, int> words = {{"a", 1}};
    assert(lookupRight(words, "b") == -1 && words.size() == 1);
    assert(lookupWrong(words, "b") == 0 && words.size() == 2);
    map<int, int> big = {{1, 5}, {2, 1}, {3, 9}, {4, 2}};
    dropSmall(big, 3);
    assert(big.size() == 2 && big.count(1) && big.count(3));

    // prev / next
    auto ar = around(s, 25);
    assert(ar.hasLow && ar.low == 20 && ar.hasHigh && ar.high == 30);
    ar = around(s, 10);
    assert(!ar.hasLow && ar.hasHigh && ar.high == 20);
    ar = around(s, 40);
    assert(ar.hasLow && ar.low == 30 && !ar.hasHigh);
    assert(kthSmallestSlow(s, 2) == 30 && rankSlow(s, 25) == 2);

    // priority queues
    assert(smallestTwoSum({4, 3, 2, 6}) == 29);
    assert(closestNode({5, 2, 2, 9}) == 1);
    vector<Task> tasks = {{1, 0, "low"}, {5, 2, "late"}, {5, 1, "early"}};
    assert(firstTask(tasks) == "early" && firstTaskLambda(tasks) == "early");
    priority_queue<int, vector<int>, greater<int>> pq;
    unordered_map<int, int> dead;
    for (int v : {3, 1, 2}) pq.push(v);
    dead[1] = 1;
    assert(smallestLive(pq, dead) == 2);

    // hashing
    unordered_map<unsigned long long, int, SplitMix64> hm;
    prepare(hm, 1000);
    for (unsigned long long k = 0; k < 1000; ++k) hm[k * 1000003ULL] = (int)k;
    assert(hm.size() == 1000 && hm[7 * 1000003ULL] == 7);
    unordered_map<pair<int, int>, int, PairHash> hp;
    hp[{1, 2}] = 5;
    hp[{2, 1}] = 6;
    assert((hp.size() == 2 && hp[{1, 2}] == 5));

    // compression
    vector<int> dist;
    auto rk = compressValues({50, 10, 50, 30}, dist);
    assert((rk == vector<int>{2, 0, 2, 1}) && dist == vector<int>({10, 30, 50}));
    auto both = compressTogether({7, 3}, {3, 9});
    assert((both.first == vector<int>{1, 0}) && (both.second == vector<int>{0, 2}));
    assert((endpointsOf({{5, 9}, {1, 5}, {9, 12}}) == vector<int>{1, 5, 9, 12}));

    // pb_ds
    OrderSet os;
    for (int v : {2, 3, 7, 9}) os.insert(v);
    assert(kthOf(os, 2) == 7 && below(os, 7) == 2 && below(os, 6) == 2 && below(os, 8) == 3);
    OrderMulti om;
    int serial = 0;
    for (int v : {4, 4, 6, 2}) addCopy(om, v, serial);
    assert(om.size() == 4 && countBelow(om, 4) == 1 && countBelow(om, 5) == 3 && countBelow(om, 7) == 4);

    // emplace
    vector<Segment> segs;
    fillSegments(segs);
    assert(segs.size() == 2 && segs[1].to == 4);
    vector<pair<int, string>> prs;
    fillPairs(prs);
    assert(prs.size() == 2 && prs[1].second == "two");
    map<string, int> wc;
    countWords(wc, "x");
    countWords(wc, "x");
    countWords(wc, "y");
    assert(wc["x"] == 2 && wc["y"] == 1);
    setLatest(wc, "x", 9);
    assert(wc["x"] == 9);
    puts("snippets ok");
}
