#include <bits/stdc++.h>
using namespace std;

// [region vec-ops]
void vecOps() {
    vector<int> v = {4, 8, 15};
    v.push_back(16);                      // end: O(1) on average
    v.pop_back();                         // end: O(1)
    v.insert(v.begin() + 1, 7);           // middle: O(n), everything behind moves one place right
    v.erase(v.begin());                   // front: O(n), everything moves one place left
    // v is now {7, 8, 15}
    assert(v.size() == 3 && v.front() == 7 && v.back() == 15);
    v.clear();                            // size 0; the memory is kept
    assert(v.empty());
}
// [endregion]

// [region erase-remove]
void dropValue(vector<int>& v, int x) {   // remove every x, keep the order of the rest
    v.erase(remove(v.begin(), v.end(), x), v.end());
}
void dropIf(vector<int>& v, int k) {      // remove every multiple of k (C++20)
    erase_if(v, [&](int a) { return a % k == 0; });
}
// [endregion]

// [region reserve]
int growthCount(int n) {                  // how many times does the buffer move while pushing n numbers?
    vector<int> v;
    int moves = 0;
    size_t cap = v.capacity();
    for (int i = 0; i < n; ++i) {
        v.push_back(i);
        if (v.capacity() != cap) { ++moves; cap = v.capacity(); }
    }
    return moves;
}
int growthCountReserved(int n) {
    vector<int> v;
    v.reserve(n);                         // one allocation, up front
    int moves = 0;
    size_t cap = v.capacity();
    for (int i = 0; i < n; ++i) {
        v.push_back(i);
        if (v.capacity() != cap) { ++moves; cap = v.capacity(); }
    }
    return moves;
}
// [endregion]

// [region string-as-container]
string sortedKey(string w) { sort(w.begin(), w.end()); return w; }        // anagram key
int countVowels(const string& s) {
    return (int)count_if(s.begin(), s.end(), [](char c) { return string("aeiou").find(c) != string::npos; });
}
string withoutSpaces(string s) { s.erase(remove(s.begin(), s.end(), ' '), s.end()); return s; }
bool isPalindrome(const string& s) {
    return equal(s.begin(), s.begin() + s.size() / 2, s.rbegin());        // first half against the reversed back
}
// [endregion]

// [region pair-in-containers]
void pairTour() {
    vector<pair<int, string>> v = {{3, "c"}, {1, "z"}, {1, "a"}};
    sort(v.begin(), v.end());                                             // by first, then second
    assert(v[0] == make_pair(1, string("a")) && v[2].first == 3);
    for (auto& [num, name] : v) num *= 10;                                // structured binding, by reference
    assert(v[0].first == 10);
    int a, b;
    tie(a, b) = make_pair(5, 6);                                          // unpack into two variables
    assert(a == 5 && b == 6);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;   // (cost, node), smallest first
    pq.push({7, 1}); pq.push({3, 2}); pq.push({3, 1});
    assert(pq.top() == make_pair(3LL, 1));
}
// [endregion]

// [region positions-by-value]
vector<pair<int, int>> sortedWithPositions(const vector<int>& a) {   // (value, original position), sorted by value
    vector<pair<int, int>> v;
    for (int i = 0; i < (int)a.size(); ++i) v.push_back({a[i], i});
    sort(v.begin(), v.end());                                         // ties are broken by the smaller position
    return v;
}
// [endregion]

// [region map-walk]
long long bumpAll(map<string, int>& m) {              // add 1 to every value, return the sum of the new values
    long long sum = 0;
    for (auto& [name, value] : m) {                   // auto&: change the map itself, copy nothing
        ++value;
        sum += value;
    }
    return sum;
}
// [endregion]

// [region set-nearest]
int nearestTo(const set<int>& s, int x) {          // value in s closest to x; ties go to the smaller; s not empty
    auto it = s.lower_bound(x);                    // first element >= x
    if (it == s.begin()) return *it;
    if (it == s.end()) return *prev(it);
    int hi = *it, lo = *prev(it);
    return x - lo <= hi - x ? lo : hi;
}
// [endregion]

// [region set-ops]
void setOps() {
    set<int> s;
    auto [pos, fresh] = s.insert(5);                // insert returns (iterator, was it new?)
    assert(fresh && *pos == 5);
    assert(!s.insert(5).second);                    // second time: nothing happens
    s.insert({9, 2, 7});
    assert(*s.begin() == 2 && *s.rbegin() == 9);    // smallest and largest
    assert(s.count(7) == 1 && s.find(8) == s.end());
    assert(*s.upper_bound(5) == 7);                 // first element > 5
    s.erase(7);                                     // by value
    s.erase(s.begin());                             // by iterator
    assert(s.size() == 2);
    multiset<int> m = {4, 4, 4, 6};
    m.erase(m.find(4));                             // one copy
    assert(m.count(4) == 2);
    m.erase(4);                                     // all the copies
    assert(m.count(4) == 0 && m.size() == 1);
}
// [endregion]

// [region first-repeat]
int firstRepeat(const string& moves) {              // the step on which a walker first stands on a visited cell, or -1
    set<pair<int, int>> seen;
    int x = 0, y = 0;
    seen.insert({x, y});
    for (int i = 0; i < (int)moves.size(); ++i) {
        char c = moves[i];
        if (c == 'R') ++x;
        else if (c == 'L') --x;
        else if (c == 'U') ++y;
        else --y;
        if (!seen.insert({x, y}).second) return i + 1;   // insert says whether the cell was new
    }
    return -1;
}
// [endregion]

// [region window-multiset]
vector<int> windowSpread(const vector<int>& a, int k) {     // max - min of every window of k numbers
    multiset<int> w;
    vector<int> out;
    for (int i = 0; i < (int)a.size(); ++i) {
        w.insert(a[i]);
        if (i >= k) w.erase(w.find(a[i - k]));              // remove ONE copy of the number that left
        if (i >= k - 1) out.push_back(*w.rbegin() - *w.begin());
    }
    return out;
}
// [endregion]

// [region map-ops]
void mapOps() {
    map<string, int> m;
    for (string w : {"b", "a", "b", "c", "b"}) ++m[w];          // [] creates the key with value 0, then ++
    assert(m["b"] == 3 && m.size() == 3);
    assert(m.count("zzz") == 0 && m.size() == 3);               // count does not create
    assert(m.find("a")->second == 1);
    assert(m.begin()->first == "a" && m.rbegin()->first == "c");  // sorted by key
    m.erase("a");
    assert(m.size() == 2);
    unordered_map<int, int> u;
    u[10] += 5; u[10] += 1;
    assert(u.at(10) == 6);
}
// [endregion]

// [region map-group]
map<string, vector<int>> groupByKey(const vector<string>& words) {     // anagram classes: key -> positions
    map<string, vector<int>> g;
    for (int i = 0; i < (int)words.size(); ++i) g[sortedKey(words[i])].push_back(i);
    return g;
}
// [endregion]

// [region custom-hash]
struct SplitMix {                                   // a hash that mixes all bits
    size_t operator()(unsigned long long x) const {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return (size_t)(x ^ (x >> 31));
    }
};
// use: unordered_map<long long, int, SplitMix> m;  m.reserve(1 << 20);
// [endregion]

// [region brackets]
bool balanced(const string& s) {                    // () [] {} only
    vector<char> st;                                // a vector used as a stack works just as well
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') st.push_back(c);
        else {
            if (st.empty()) return false;
            char o = st.back(); st.pop_back();
            if ((c == ')' && o != '(') || (c == ']' && o != '[') || (c == '}' && o != '{')) return false;
        }
    }
    return st.empty();
}
// [endregion]

// [region min-heap]
long long joinCost(vector<long long> len) {         // join all ropes; joining two costs their total length
    priority_queue<long long, vector<long long>, greater<>> pq(len.begin(), len.end());
    long long total = 0;
    while (pq.size() > 1) {
        long long a = pq.top(); pq.pop();
        long long b = pq.top(); pq.pop();
        total += a + b;
        pq.push(a + b);
    }
    return total;
}
// [endregion]

// [region deque-cards]
int lastCard(int n) {                               // throw the top card away, move the next one to the bottom
    deque<int> d;
    for (int i = 1; i <= n; ++i) d.push_back(i);
    while (d.size() > 1) {
        d.pop_front();
        d.push_back(d.front());
        d.pop_front();
    }
    return d.front();
}
// [endregion]

// [region queue-order]
vector<int> serveOrder(int n, int step) {           // every step-th person leaves the circle
    queue<int> q;
    for (int i = 1; i <= n; ++i) q.push(i);
    vector<int> out;
    while (!q.empty()) {
        for (int i = 1; i < step; ++i) { q.push(q.front()); q.pop(); }
        out.push_back(q.front()); q.pop();
    }
    return out;
}
// [endregion]

// [region iter-erase]
void eraseEvens(set<int>& s) {                      // erase while walking: use the iterator erase returns
    for (auto it = s.begin(); it != s.end();) {
        if (*it % 2 == 0) it = s.erase(it);
        else ++it;
    }
}
// [endregion]

// [region iter-misc]
void iterTour() {
    vector<int> v = {10, 20, 30, 40};
    auto it = find(v.begin(), v.end(), 30);
    assert(it - v.begin() == 2);                    // index of the element
    assert(distance(v.begin(), it) == 2);
    assert(*next(it) == 40 && *prev(it) == 20);
    advance(it, -1);
    assert(*it == 20);
    auto r = find(v.rbegin(), v.rend(), 20);        // search from the back
    assert(r.base() - v.begin() == 2);              // base() is the plain iterator one step further on
    set<int> s = {1, 3, 5};
    assert(*next(s.begin(), 2) == 5);               // k steps on a set: O(k)
}
// [endregion]

// [region algo-tour]
void algoTour() {
    vector<int> v = {5, 1, 4, 1, 3};
    assert(accumulate(v.begin(), v.end(), 0LL) == 14);
    assert(count(v.begin(), v.end(), 1) == 2);
    assert(find(v.begin(), v.end(), 4) - v.begin() == 2);
    assert(*min_element(v.begin(), v.end()) == 1 && *max_element(v.begin(), v.end()) == 5);
    assert(max_element(v.begin(), v.end()) - v.begin() == 0);
    sort(v.begin(), v.end());                       // 1 1 3 4 5
    assert(lower_bound(v.begin(), v.end(), 1) - v.begin() == 0);
    assert(upper_bound(v.begin(), v.end(), 1) - v.begin() == 2);
    assert(binary_search(v.begin(), v.end(), 4) && !binary_search(v.begin(), v.end(), 2));
    reverse(v.begin(), v.end());                    // 5 4 3 1 1
    assert(v.front() == 5 && v.back() == 1);
    vector<int> id(5);
    iota(id.begin(), id.end(), 0);                  // 0 1 2 3 4
    vector<long long> pre(5);
    partial_sum(v.begin(), v.end(), pre.begin());   // 5 9 12 13 14
    assert(pre[4] == 14);
    assert(all_of(v.begin(), v.end(), [](int a) { return a > 0; }));
    fill(id.begin(), id.end(), 7);
    assert(id[3] == 7);
}
// [endregion]

// [region next-perm]
int cheapestOrder(const vector<vector<int>>& cost) {   // try every order of n jobs: cost[a][b] = cost of b right after a
    int n = (int)cost.size();
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);                       // start from the sorted order, or orders are missed
    int best = INT_MAX;
    do {
        int total = 0;
        for (int i = 0; i + 1 < n; ++i) total += cost[p[i]][p[i + 1]];
        best = min(best, total);
    } while (next_permutation(p.begin(), p.end()));
    return best;
}
// [endregion]

int main() {
    vecOps();
    vector<int> v = {1, 2, 3, 2, 4, 2};
    dropValue(v, 2);
    assert((v == vector<int>{1, 3, 4}));
    v = {3, 4, 6, 7, 9};
    dropIf(v, 3);
    assert((v == vector<int>{4, 7}));
    assert(growthCountReserved(1000) == 0 && growthCount(1000) >= 10);
    assert(sortedKey("listen") == sortedKey("silent") && sortedKey("ab") != sortedKey("bb"));
    assert(countVowels("education") == 5 && withoutSpaces("a b  c") == "abc");
    assert(isPalindrome("level") && isPalindrome("abba") && !isPalindrome("abca") && isPalindrome(""));
    pairTour();
    assert((sortedWithPositions({30, 10, 20}) == vector<pair<int, int>>{{10, 1}, {20, 2}, {30, 0}}));
    assert((sortedWithPositions({5, 5, 1}) == vector<pair<int, int>>{{1, 2}, {5, 0}, {5, 1}}));
    map<string, int> bm = {{"apple", 3}, {"fig", 5}};
    assert(bumpAll(bm) == 10 && bm["apple"] == 4 && bm["fig"] == 6);
    set<int> s = {1, 5, 9};
    assert(nearestTo(s, 0) == 1 && nearestTo(s, 3) == 1 && nearestTo(s, 4) == 5 && nearestTo(s, 7) == 5 && nearestTo(s, 100) == 9);
    setOps();
    assert(firstRepeat("RRULLD") == 6 && firstRepeat("RRR") == -1 && firstRepeat("RL") == 2 && firstRepeat("") == -1);
    assert((windowSpread({1, 5, 2, 8, 3}, 3) == vector<int>{4, 6, 6}));
    assert((windowSpread({4, 4, 4}, 2) == vector<int>{0, 0}));
    mapOps();
    auto g = groupByKey({"eat", "tea", "tan", "ate", "nat"});
    assert(g.size() == 2 && g["aet"] == (vector<int>{0, 1, 3}));
    unordered_map<long long, int, SplitMix> um;
    um.reserve(1 << 10);
    um[1LL << 40] = 3;
    assert(um[1LL << 40] == 3);
    assert(balanced("([]{})") && !balanced("(]") && !balanced("(()") && !balanced(")(") && balanced(""));
    assert(joinCost({1, 2, 3}) == 9 && joinCost({5}) == 0 && joinCost({4, 4, 4, 4}) == 32);
    assert(lastCard(1) == 1 && lastCard(4) == 4 && lastCard(7) == 6);
    assert((serveOrder(5, 2) == vector<int>{2, 4, 1, 5, 3}));
    set<int> t = {1, 2, 3, 4, 5, 6};
    eraseEvens(t);
    assert((t == set<int>{1, 3, 5}));
    iterTour();
    algoTour();
    assert(cheapestOrder({{0, 5, 9}, {5, 0, 1}, {9, 1, 0}}) == 6);
    cout << "snippets ok\n";
}
