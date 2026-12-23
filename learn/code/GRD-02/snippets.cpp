// Snippets for GRD-02: every region below is quoted in the articles, and main() checks each one.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region select-earliest-end]
// Events as (start, end). Returns the chosen events in the order they are taken. An event may start at the moment the last one ends.
vector<pair<int, int>> chooseEvents(vector<pair<int, int>> ev) {
    sort(ev.begin(), ev.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.second != b.second ? a.second < b.second : a.first < b.first;
    });
    vector<pair<int, int>> chosen;
    int lastEnd = INT_MIN;
    for (auto e : ev)
        if (e.first >= lastEnd) {
            chosen.push_back(e);
            lastEnd = e.second;
        }
    return chosen;
}
// [endregion]

// [region stays-ahead-check]
// "Greedy stays ahead": for every k up to the size of the other solution, the greedy k-th event finishes no later than the other k-th event.
// Both lists must be in time order.
bool staysAhead(const vector<pair<int, int>>& greedy, const vector<pair<int, int>>& other) {
    if (greedy.size() < other.size()) return false;          // the greedy list can never be shorter
    for (size_t k = 0; k < other.size(); ++k)
        if (greedy[k].second > other[k].second) return false;
    return true;
}
// [endregion]

// [region edf-order]
// Jobs as (duration, due). Run them by due time, earliest first, and return the largest lateness (0 if nobody is late).
ll worstLateness(const vector<pair<ll, ll>>& jobs) {         // jobs in the order they are run
    ll clock = 0, worst = 0;
    for (auto [t, d] : jobs) {
        clock += t;
        worst = max(worst, clock - d);
    }
    return worst;
}
vector<pair<ll, ll>> byDueDate(vector<pair<ll, ll>> jobs) {
    sort(jobs.begin(), jobs.end(), [](const pair<ll, ll>& a, const pair<ll, ll>& b) { return a.second < b.second; });
    return jobs;
}
// [endregion]

// [region inversions]
// An inversion is a pair of jobs where the one that is due LATER is run EARLIER. A schedule has no inversions exactly when it is sorted by due time.
int inversions(const vector<pair<ll, ll>>& order) {
    int count = 0;
    for (size_t i = 0; i < order.size(); ++i)
        for (size_t j = i + 1; j < order.size(); ++j)
            if (order[i].second > order[j].second) ++count;
    return count;
}
// [endregion]

// [region swap-neighbours]
// Swap two neighbours that form an inversion. The worst lateness of the whole schedule does not go up.
bool swapKeepsWorstLateness(vector<pair<ll, ll>> order, size_t i) {   // order[i] and order[i + 1] are an inversion
    ll before = worstLateness(order);
    swap(order[i], order[i + 1]);
    return worstLateness(order) <= before;
}
// [endregion]

// [region digits-stack]
// Smallest string after deleting exactly k characters: keep a stack, and pop a larger character when a smaller one arrives.
string smallestAfterDeleting(const string& s, int k) {
    string keep;
    for (char c : s) {
        while (k > 0 && !keep.empty() && keep.back() > c) { keep.pop_back(); --k; }
        keep.push_back(c);
    }
    keep.resize(keep.size() - k);
    return keep;
}
// [endregion]

// [region merge-smallest]
// Two strings are read from the front. Each step moves the front character of one string to the answer. To get the smallest answer, take
// the front of the string whose REMAINING text is smaller; a sentinel above every letter makes a prefix lose the tie correctly.
string smallestMerge(string a, string b) {
    a += '~'; b += '~';                                      // '~' is larger than every letter
    string out;
    size_t i = 0, j = 0;
    while (i + 1 < a.size() || j + 1 < b.size()) {
        if (a.compare(i, string::npos, b, j, string::npos) <= 0 && i + 1 < a.size()) out += a[i++];
        else if (j + 1 < b.size()) out += b[j++];
        else out += a[i++];
    }
    return out;
}
// [endregion]

// [region johnson-order]
// Johnson's rule for two machines, jobs as (a, b).
vector<pair<ll, ll>> johnsonOrder(const vector<pair<ll, ll>>& jobs) {
    vector<pair<ll, ll>> front, back;
    for (auto j : jobs) (j.first <= j.second ? front : back).push_back(j);
    sort(front.begin(), front.end(), [](const auto& x, const auto& y) { return x.first < y.first; });
    sort(back.begin(), back.end(), [](const auto& x, const auto& y) { return x.second > y.second; });
    front.insert(front.end(), back.begin(), back.end());
    return front;
}
ll makespan(const vector<pair<ll, ll>>& order) {
    ll endA = 0, endB = 0;
    for (auto [a, b] : order) {
        endA += a;
        endB = max(endB, endA) + b;
    }
    return endB;
}
// [endregion]

// [region huffman-codes]
// Build a Huffman code. Returns one bit string per letter. Ties are broken by the smaller node number, so the result is repeatable.
vector<string> huffmanCodes(const vector<ll>& freq) {
    int n = (int)freq.size();
    vector<ll> weight(freq.begin(), freq.end());
    vector<array<int, 2>> child(n, {-1, -1});
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> rare;
    for (int i = 0; i < n; ++i) rare.push({weight[i], i});
    while (rare.size() > 1) {
        auto [w1, a] = rare.top(); rare.pop();
        auto [w2, b] = rare.top(); rare.pop();
        weight.push_back(w1 + w2);
        child.push_back({a, b});                             // the rarer subtree gets bit 0
        rare.push({w1 + w2, (int)weight.size() - 1});
    }
    vector<string> code(n);
    vector<pair<int, string>> stack = {{(int)weight.size() - 1, ""}};
    while (!stack.empty()) {
        auto [v, bits] = stack.back();
        stack.pop_back();
        if (v < n) { code[v] = bits; continue; }
        stack.push_back({child[v][0], bits + "0"});
        stack.push_back({child[v][1], bits + "1"});
    }
    return code;
}
// [endregion]

// [region sum-abs]
// The cost of the point x for the numbers a, with exponent 1 (distances) and exponent 2 (squared distances).
ll sumAbs(const vector<ll>& a, ll x) {
    ll s = 0;
    for (ll v : a) s += llabs(v - x);
    return s;
}
ll sumSquares(const vector<ll>& a, ll x) {
    ll s = 0;
    for (ll v : a) s += (v - x) * (v - x);
    return s;
}
// [endregion]

// [region median-mean]
// Best x for the exponent 1 is a median; for the exponent 2 it is the mean (rounded to an integer when x must be an integer).
ll medianOf(vector<ll> a) {
    nth_element(a.begin(), a.begin() + a.size() / 2, a.end());
    return a[a.size() / 2];
}
ll meanRounded(const vector<ll>& a) {
    ll total = accumulate(a.begin(), a.end(), 0LL), n = (ll)a.size();
    ll low = total / n - (total % n < 0);                    // floor
    return sumSquares(a, low) <= sumSquares(a, low + 1) ? low : low + 1;
}
// [endregion]

// [region lru-misses]
// For comparison: least recently used. On a miss with a full cache, evict the page whose last use is the oldest.
int lruMisses(int k, const vector<int>& req) {
    list<int> order;                                         // front = most recently used
    int misses = 0;
    for (int page : req) {
        auto it = find(order.begin(), order.end(), page);
        if (it != order.end()) order.erase(it);
        else {
            ++misses;
            if ((int)order.size() == k) order.pop_back();
        }
        order.push_front(page);
    }
    return misses;
}
// [endregion]

// [region optimal-misses]
// Farthest in the future, the simple way: O(n k). On a miss with a full cache, evict the cached page whose next request is the latest.
int optimalMisses(int k, const vector<int>& req) {
    int n = (int)req.size(), misses = 0;
    vector<int> cache;
    for (int i = 0; i < n; ++i) {
        if (find(cache.begin(), cache.end(), req[i]) != cache.end()) continue;
        ++misses;
        if ((int)cache.size() < k) { cache.push_back(req[i]); continue; }
        int victim = 0, far = -1;
        for (int j = 0; j < k; ++j) {
            int when = (int)(find(req.begin() + i + 1, req.end(), cache[j]) - req.begin());   // n if it is never requested again
            if (when > far) { far = when; victim = j; }
        }
        cache[victim] = req[i];
    }
    return misses;
}
// [endregion]

// [region greedy-coins]
// The cashier: the largest coin that fits, again and again. Coins in increasing order.
int greedyCoins(const vector<int>& coins, int amount) {
    int used = 0;
    for (int j = (int)coins.size() - 1; j >= 0; --j) {
        used += amount / coins[j];
        amount %= coins[j];
    }
    return used;
}
// [endregion]

// [region best-coins]
// The true fewest coins, by the usual table: best[x] = 1 + the best of best[x - coin].
vector<int> bestCoins(const vector<int>& coins, int limit) {
    vector<int> best(limit + 1, INT_MAX);
    best[0] = 0;
    for (int x = 1; x <= limit; ++x)
        for (int coin : coins)
            if (coin <= x && best[x - coin] + 1 < best[x]) best[x] = best[x - coin] + 1;
    return best;
}
// [endregion]

// [region density-greedy]
// Whole-item bag by value per kilo, richest first. Items as (weight, value).
int densityGreedy(vector<pair<int, int>> items, int capacity) {
    sort(items.begin(), items.end(), [](const auto& a, const auto& b) { return a.second * b.first > b.second * a.first; });
    int value = 0;
    for (auto [w, v] : items)
        if (w <= capacity) { capacity -= w; value += v; }
    return value;
}
// [endregion]

int bagBrute(const vector<pair<int, int>>& items, int capacity) {
    int n = (int)items.size(), best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int w = 0, v = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) { w += items[i].first; v += items[i].second; }
        if (w <= capacity) best = max(best, v);
    }
    return best;
}

ll bruteWorst(vector<pair<ll, ll>> jobs) {
    sort(jobs.begin(), jobs.end());
    ll best = LLONG_MAX;
    do best = min(best, worstLateness(jobs)); while (next_permutation(jobs.begin(), jobs.end()));
    return best;
}
string bruteMerge(const string& a, const string& b) {
    if (a.empty()) return b;
    if (b.empty()) return a;
    return min(a[0] + bruteMerge(a.substr(1), b), b[0] + bruteMerge(a, b.substr(1)));
}
ll bruteHuffman(vector<ll> w) {
    if (w.size() <= 1) return 0;
    ll best = LLONG_MAX;
    for (size_t i = 0; i < w.size(); ++i)
        for (size_t j = i + 1; j < w.size(); ++j) {
            vector<ll> next;
            for (size_t k = 0; k < w.size(); ++k) if (k != i && k != j) next.push_back(w[k]);
            next.push_back(w[i] + w[j]);
            best = min(best, w[i] + w[j] + bruteHuffman(next));
        }
    return best;
}
int bruteMisses(int k, const vector<int>& req, size_t i, vector<int> cache) {
    if (i == req.size()) return 0;
    if (find(cache.begin(), cache.end(), req[i]) != cache.end()) return bruteMisses(k, req, i + 1, cache);
    if ((int)cache.size() < k) { cache.push_back(req[i]); return 1 + bruteMisses(k, req, i + 1, cache); }
    int best = INT_MAX;
    for (int j = 0; j < k; ++j) {
        auto c = cache;
        c[j] = req[i];
        best = min(best, 1 + bruteMisses(k, req, i + 1, c));
    }
    return best;
}

int main() {
    mt19937 rng(20270111);
    // activity selection and stays ahead
    {
        vector<pair<int, int>> ev = {{1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 9}, {5, 9}, {6, 10}, {8, 11}};
        auto g = chooseEvents(ev);
        assert((g == vector<pair<int, int>>{{1, 4}, {5, 7}, {8, 11}}));
        for (int round = 0; round < 300; ++round) {
            int n = 1 + rng() % 8;
            vector<pair<int, int>> v;
            for (int i = 0; i < n; ++i) { int a = rng() % 10, b = a + rng() % 5; v.push_back({a, b}); }
            auto greedy = chooseEvents(v);
            size_t bestSize = 0;
            for (int mask = 0; mask < (1 << n); ++mask) {
                vector<pair<int, int>> pick;
                for (int i = 0; i < n; ++i) if (mask >> i & 1) pick.push_back(v[i]);
                sort(pick.begin(), pick.end(), [](const auto& a, const auto& b) { return a.second != b.second ? a.second < b.second : a.first < b.first; });
                bool ok = true;
                for (size_t i = 1; i < pick.size(); ++i) if (pick[i].first < pick[i - 1].second) ok = false;
                if (!ok) continue;
                bestSize = max(bestSize, pick.size());
                // every compatible list, optimal or not, is kept behind the greedy list as far as it goes
                for (size_t k = 0; k < pick.size(); ++k) assert(k < greedy.size() && greedy[k].second <= pick[k].second);
                if (pick.size() == greedy.size()) assert(staysAhead(greedy, pick));
            }
            assert(greedy.size() == bestSize);
        }
    }
    // lateness
    {
        vector<pair<ll, ll>> jobs = {{3, 6}, {2, 8}, {1, 9}, {4, 9}};
        assert(worstLateness(byDueDate(jobs)) == 1 && bruteWorst(jobs) == 1);
        for (int round = 0; round < 500; ++round) {
            int n = 1 + rng() % 6;
            vector<pair<ll, ll>> v;
            for (int i = 0; i < n; ++i) v.push_back({1 + (ll)(rng() % 5), (ll)(rng() % 14)});
            assert(worstLateness(byDueDate(v)) == bruteWorst(v));
            assert(inversions(byDueDate(v)) == 0);
            for (size_t i = 0; i + 1 < v.size(); ++i)
                if (v[i].second > v[i + 1].second) assert(swapKeepsWorstLateness(v, i));
        }
    }
    // digits and merging strings
    {
        assert(smallestAfterDeleting("1432219", 3) == "1219");
        assert(smallestAfterDeleting("10200", 1) == "0200");
        assert(smallestAfterDeleting("9", 0) == "9");
        assert(smallestAfterDeleting("12345", 2) == "123");
        assert(smallestAfterDeleting("54321", 2) == "321");
        assert(smallestMerge("JACK", "DANIEL") == "DAJACKNIEL");
        assert(smallestMerge("ABACABA", "ABACABA") == "AABABACABACABA");
        for (int round = 0; round < 400; ++round) {
            string a, b;
            for (int i = rng() % 6; i > 0; --i) a += char('a' + rng() % 3);
            for (int i = rng() % 6; i > 0; --i) b += char('a' + rng() % 3);
            assert(smallestMerge(a, b) == bruteMerge(a, b));
            string s;
            int n = 1 + rng() % 8;
            for (int i = 0; i < n; ++i) s += char('0' + rng() % 4);
            int k = rng() % n;
            string best;
            bool have = false;
            for (int mask = 0; mask < (1 << n); ++mask) {
                if (__builtin_popcount(mask) != n - k) continue;
                string t;
                for (int i = 0; i < n; ++i) if (mask >> i & 1) t += s[i];
                if (!have || t < best) { best = t; have = true; }
            }
            assert(smallestAfterDeleting(s, k) == best);
        }
    }
    // Johnson's rule
    {
        vector<pair<ll, ll>> jobs = {{4, 5}, {4, 1}, {10, 4}, {6, 10}, {2, 3}};
        assert(makespan(johnsonOrder(jobs)) == 27);
        for (int round = 0; round < 500; ++round) {
            int n = 1 + rng() % 6;
            vector<pair<ll, ll>> v;
            for (int i = 0; i < n; ++i) v.push_back({1 + (ll)(rng() % 6), 1 + (ll)(rng() % 6)});
            sort(v.begin(), v.end());
            ll best = LLONG_MAX;
            auto p = v;
            do best = min(best, makespan(p)); while (next_permutation(p.begin(), p.end()));
            assert(makespan(johnsonOrder(v)) == best);
        }
    }
    // Huffman
    {
        vector<ll> f = {45, 13, 12, 16, 9, 5};
        auto code = huffmanCodes(f);
        assert((code == vector<string>{"0", "101", "100", "111", "1101", "1100"}));
        ll total = 0;
        for (size_t i = 0; i < f.size(); ++i) total += f[i] * (ll)code[i].size();
        assert(total == 224 && total == bruteHuffman(f));
        for (int round = 0; round < 300; ++round) {
            int n = 2 + rng() % 5;
            vector<ll> w;
            for (int i = 0; i < n; ++i) w.push_back(1 + rng() % 9);
            auto c = huffmanCodes(w);
            ll cost = 0;
            for (int i = 0; i < n; ++i) {
                cost += w[i] * (ll)c[i].size();
                for (int j = 0; j < n; ++j) if (i != j) assert(c[j].compare(0, c[i].size(), c[i]) != 0);   // no code starts another
            }
            assert(cost == bruteHuffman(w));
        }
    }
    // minimising sums
    {
        vector<ll> a = {1, 2, 9, 2, 6};
        assert(medianOf(a) == 2 && sumAbs(a, 2) == 12 && meanRounded(a) == 4 && sumSquares(a, 4) == 46);
        for (int round = 0; round < 400; ++round) {
            int n = 1 + rng() % 8;
            vector<ll> v;
            for (int i = 0; i < n; ++i) v.push_back((ll)(rng() % 21) - 10);
            ll bestAbs = LLONG_MAX, bestSq = LLONG_MAX;
            for (ll x = -12; x <= 12; ++x) { bestAbs = min(bestAbs, sumAbs(v, x)); bestSq = min(bestSq, sumSquares(v, x)); }
            assert(sumAbs(v, medianOf(v)) == bestAbs);
            assert(sumSquares(v, meanRounded(v)) == bestSq);
        }
    }
    // caching
    {
        vector<int> req = {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5};
        assert(optimalMisses(3, req) == 7 && bruteMisses(3, req, 0, {}) == 7 && lruMisses(3, req) == 10);
        for (int round = 0; round < 400; ++round) {
            int n = 1 + rng() % 10, k = 1 + rng() % 3;
            vector<int> v;
            for (int i = 0; i < n; ++i) v.push_back(1 + rng() % 5);
            assert(optimalMisses(k, v) == bruteMisses(k, v, 0, {}));
            assert(optimalMisses(k, v) <= lruMisses(k, v));
        }
    }
    // coins
    {
        assert(greedyCoins({1, 3, 4}, 6) == 3 && bestCoins({1, 3, 4}, 6)[6] == 2);
        assert(greedyCoins({1, 5, 8}, 10) == 3 && bestCoins({1, 5, 8}, 10)[10] == 2);
        vector<int> euro = {1, 2, 5, 10, 20, 50, 100, 200};
        auto best = bestCoins(euro, 400);
        for (int x = 1; x <= 400; ++x) assert(greedyCoins(euro, x) == best[x]);
        assert(greedyCoins(euro, 520) == 4);
    }
    // whole-item bag by density
    {
        vector<pair<int, int>> items = {{6, 30}, {5, 24}, {5, 24}};
        assert(densityGreedy(items, 10) == 30 && bagBrute(items, 10) == 48);
    }
    puts("snippets ok");
}
