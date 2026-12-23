// Snippets for DP-01. Each region is shown in an article section; main checks every one on small inputs.
#include <bits/stdc++.h>
using namespace std;

// [region exhaustive-pick]
// Try everything: from position i on, either skip number i or take it and jump over its neighbour.
// The same (i) is reached again and again, so the work doubles every few steps.
long long pickAll(const vector<long long>& a, int i) {
    if (i >= (int)a.size()) return 0;
    return max(pickAll(a, i + 1), a[i] + pickAll(a, i + 2));
}
// [endregion]

// [region best-pick]
// The same idea with a table. best[i] answers one question: "what is the largest sum using only the first i numbers?"
long long bestPick(const vector<long long>& a) {
    int n = (int)a.size();
    vector<long long> best(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        long long skip = best[i - 1];
        long long take = a[i - 1] + (i >= 2 ? best[i - 2] : 0);
        best[i] = max(skip, take);
    }
    return best[n];
}
// [endregion]

// [region triangle]
// A state with two coordinates: t[r][c] ends up as the best sum of a walk that starts at cell (r, c) and goes down.
long long bestDescent(vector<vector<long long>> t) {
    int n = (int)t.size();
    for (int r = n - 2; r >= 0; --r)
        for (int c = 0; c <= r; ++c)
            t[r][c] += max(t[r + 1][c], t[r + 1][c + 1]);
    return t[0][0];
}
// [endregion]

// [region memo-tilings]
// Memoisation: write the recursion as you would for brute force, and remember every answer in a table.
// -1 means "not computed yet". `calls` counts how many times the function body really runs.
const long long MOD = 1000000007;
long long calls = 0;
long long tilingsMemo(int n, vector<long long>& memo) {
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];                       // already known: no work
    ++calls;
    return memo[n] = (tilingsMemo(n - 1, memo) + 2 * tilingsMemo(n - 2, memo)) % MOD;
}
// [endregion]

// [region table-tilings]
// The table version: fill the same answers from the smallest case upwards, with no recursion at all.
long long tilingsTable(int n) {
    vector<long long> ways(n + 2, 0);
    ways[0] = ways[1] = 1;
    for (int i = 2; i <= n; ++i) ways[i] = (ways[i - 1] + 2 * ways[i - 2]) % MOD;
    return ways[n];
}
// [endregion]

// [region count-strings]
// A state with a little memory of the past: the last bit and the length of the final run (1 or 2).
long long countStrings(int n) {
    long long ways[2][3] = {{0, 1, 0}, {0, 1, 0}};
    for (int length = 2; length <= n; ++length) {
        long long next[2][3] = {{0, 0, 0}, {0, 0, 0}};
        for (int bit = 0; bit < 2; ++bit) {
            next[bit][1] = (ways[1 - bit][1] + ways[1 - bit][2]) % MOD;
            next[bit][2] = ways[bit][1];
        }
        for (int bit = 0; bit < 2; ++bit)
            for (int run = 1; run <= 2; ++run) ways[bit][run] = next[bit][run];
    }
    long long total = 0;
    for (int bit = 0; bit < 2; ++bit)
        for (int run = 1; run <= 2; ++run) total += ways[bit][run];
    return total % MOD;
}
// [endregion]

// [region count-cuts]
// Counting with a prefix as the state: ways[i] = number of ways to write the first i letters as a sequence of words.
long long countCuts(const string& text, const vector<string>& words) {
    int n = (int)text.size();
    vector<long long> ways(n + 1, 0);
    ways[0] = 1;
    for (int i = 1; i <= n; ++i)
        for (const string& w : words) {
            int len = (int)w.size();
            if (len <= i && text.compare(i - len, len, w) == 0) ways[i] = (ways[i] + ways[i - len]) % MOD;
        }
    return ways[n];
}
// [endregion]

// [region rod]
// Minimum or maximum instead of a count: best[len] = largest revenue from a rod of length len.
long long bestRevenue(const vector<long long>& price) {
    int n = (int)price.size() - 1;
    vector<long long> best(n + 1, 0);
    for (int len = 1; len <= n; ++len)
        for (int first = 1; first <= len; ++first)
            best[len] = max(best[len], price[first] + best[len - first]);
    return best[n];
}
// [endregion]

// [region passes]
// cost[i] = the smallest price that covers the first i travel days. A pass that ends today covers a window of days,
// so the cost before the window opens plus the price of the pass is a candidate. Two pointers find the windows.
long long cheapest(const vector<long long>& day, long long c1, long long c7, long long c30) {
    int n = (int)day.size();
    vector<long long> cost(n + 1, 0);
    int from7 = 0, from30 = 0;
    for (int i = 1; i <= n; ++i) {
        long long today = day[i - 1];
        while (day[from7] <= today - 7) ++from7;
        while (day[from30] <= today - 30) ++from30;
        cost[i] = min({cost[i - 1] + c1, cost[from7] + c7, cost[from30] + c30});
    }
    return cost[n];
}
// [endregion]

// [region sequences]
// When the order of the parts matters, the answer for a sum s is built by choosing the LAST part.
// ends[s][p] = sequences adding up to s whose last number is p; total[s] = sum over p.
// The rule "no equal neighbours" removes the sequences that already end in p.
long long countSequences(int n, int k) {
    vector<vector<long long>> ends(n + 1, vector<long long>(k + 1, 0));
    vector<long long> total(n + 1, 0);
    total[0] = 1;
    for (int s = 1; s <= n; ++s)
        for (int p = 1; p <= k && p <= s; ++p) {
            ends[s][p] = (total[s - p] - ends[s - p][p] + MOD) % MOD;
            total[s] = (total[s] + ends[s][p]) % MOD;
        }
    return total[n];
}
// [endregion]

// [region distinct-parts]
// When the order does not matter, decide about the parts one at a time: take part p or leave it.
// Going downwards in s makes sure that each part is used at most once.
long long countDistinct(int n) {
    vector<long long> ways(n + 1, 0);
    ways[0] = 1;
    for (int part = 1; part <= n; ++part)
        for (int s = n; s >= part; --s) ways[s] = (ways[s] + ways[s - part]) % MOD;
    return ways[n];
}
// [endregion]

// [region fewest-ops]
// Steps on a number line: steps[v] = fewest operations that turn 1 into v, looking at the last operation.
int fewestOperations(int n) {
    vector<int> steps(n + 1, 0);
    for (int v = 2; v <= n; ++v) {
        steps[v] = steps[v - 1] + 1;
        if (v % 2 == 0) steps[v] = min(steps[v], steps[v / 2] + 1);
        if (v % 3 == 0) steps[v] = min(steps[v], steps[v / 3] + 1);
    }
    return steps[n];
}
// [endregion]

// [region stepping]
// Digits as positions: ending[x] = numbers of the current length whose last digit is x.
long long countStepping(int digits) {
    vector<long long> ending(10, 0);
    for (int x = 1; x <= 9; ++x) ending[x] = 1;
    for (int length = 2; length <= digits; ++length) {
        vector<long long> next(10, 0);
        for (int x = 0; x <= 9; ++x)
            for (int before = max(0, x - 1); before <= min(9, x + 1); ++before) next[x] = (next[x] + ending[before]) % MOD;
        ending.swap(next);
    }
    long long total = 0;
    for (long long c : ending) total += c;
    return total % MOD;
}
// [endregion]

// [region grid-route]
// A grid state is a cell: best[r][c] = largest sum of a route from the top-left corner to (r, c), moving right or down.
long long richestRoute(const vector<vector<long long>>& cell) {
    int h = (int)cell.size(), w = (int)cell[0].size();
    vector<vector<long long>> best(h, vector<long long>(w, 0));
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            long long before = 0;
            if (r > 0 && c > 0) before = max(best[r - 1][c], best[r][c - 1]);
            else if (r > 0) before = best[r - 1][c];
            else if (c > 0) before = best[r][c - 1];
            best[r][c] = cell[r][c] + before;
        }
    return best[h - 1][w - 1];
}
// [endregion]

// [region free-square]
// side[r][c] = side of the largest free square whose bottom-right corner is (r, c).
int largestSquare(const vector<string>& grid) {
    int h = (int)grid.size(), w = (int)grid[0].size();
    vector<vector<int>> side(h, vector<int>(w, 0));
    int best = 0;
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            if (grid[r][c] == '#') continue;
            side[r][c] = (r == 0 || c == 0) ? 1 : 1 + min({side[r - 1][c], side[r][c - 1], side[r - 1][c - 1]});
            best = max(best, side[r][c]);
        }
    return best;
}
// [endregion]

// [region trading]
// One number is not enough: the best money depends on what we hold. Three states, updated together every day.
long long bestProfit(const vector<long long>& price) {
    const long long NEG = -(1LL << 60);
    long long holding = NEG, soldToday = NEG, freeMoney = 0;
    for (long long p : price) {
        long long nextHolding = max(holding, freeMoney - p);
        long long nextSoldToday = holding == NEG ? NEG : holding + p;
        long long nextFree = max(freeMoney, soldToday);
        holding = nextHolding;
        soldToday = nextSoldToday;
        freeMoney = nextFree;
    }
    return max(soldToday, freeMoney);
}
// [endregion]

// [region zigzag]
// up = best zigzag in the prefix whose last step goes up; down = best whose last step goes down.
int longestZigzag(const vector<long long>& a) {
    int up = 1, down = 1;
    for (size_t i = 1; i < a.size(); ++i) {
        if (a[i] > a[i - 1]) up = down + 1;
        else if (a[i] < a[i - 1]) down = up + 1;
    }
    return max(up, down);
}
// [endregion]

// [region split-blocks]
// Two numbers in the state: cost[j][i] = smallest cost of cutting the first i numbers into exactly j blocks.
long long cheapestSplit(const vector<long long>& a, int k) {
    int n = (int)a.size();
    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + a[i];
    const long long INF = 1LL << 62;
    vector<vector<long long>> cost(k + 1, vector<long long>(n + 1, INF));
    cost[0][0] = 0;
    for (int j = 1; j <= k; ++j)
        for (int i = j; i <= n; ++i)
            for (int cut = j - 1; cut < i; ++cut)
                if (cost[j - 1][cut] < INF) {
                    long long sum = prefix[i] - prefix[cut];
                    cost[j][i] = min(cost[j][i], cost[j - 1][cut] + sum * sum);
                }
    return cost[k][n];
}
// [endregion]

// [region fence]
// Two states per post: the last two posts share a colour (same) or not (diff).
long long countFences(long long n, long long k) {
    if (n == 1) return k % MOD;
    long long same = k % MOD, diff = k * (k - 1) % MOD;
    for (long long post = 3; post <= n; ++post) {
        long long nextSame = diff;
        long long nextDiff = (same + diff) % MOD * ((k - 1) % MOD) % MOD;
        same = nextSame;
        diff = nextDiff;
    }
    return (same + diff) % MOD;
}
// [endregion]

int main() {
    assert(bestPick({2, 7, 9, 3, 1}) == 12 && bestPick({5, 1, 5}) == 10 && bestPick({-1, -2}) == 0);
    assert(pickAll({2, 7, 9, 3, 1}, 0) == 12 && pickAll({5, 1, 5}, 0) == 10);
    assert(bestDescent({{3}, {7, 4}, {2, 4, 6}, {8, 5, 9, 3}}) == 23);
    {
        vector<long long> memo(41, -1);
        long long want[] = {1, 1, 3, 5, 11, 21, 43};
        for (int n = 0; n <= 6; ++n) { vector<long long> m(8, -1); assert(tilingsMemo(n, m) == want[n] && tilingsTable(n) == want[n]); }
        calls = 0;
        assert(tilingsMemo(40, memo) == tilingsTable(40) && calls == 39);    // one real call per size 2..40
    }
    assert(countStrings(1) == 2 && countStrings(2) == 4 && countStrings(3) == 6 && countStrings(4) == 10 && countStrings(5) == 16);
    assert(countCuts("aaaa", {"a", "aa"}) == 5 && countCuts("abab", {"ab", "a", "b", "ba"}) == 5 && countCuts("a", {"b"}) == 0);
    assert(bestRevenue({0, 1, 5, 8, 9, 10, 17, 17, 20}) == 22 && bestRevenue({0, 1, 5, 8, 9}) == 10);
    assert(cheapest({1, 4, 6, 7, 8}, 2, 7, 15) == 9 && cheapest({10, 11, 12, 13, 14, 15}, 3, 7, 7) == 7);
    assert(countSequences(5, 3) == 4 && countSequences(1, 1) == 1 && countSequences(2, 1) == 0 && countSequences(6, 6) == 14);
    assert(countDistinct(9) == 8 && countDistinct(10) == 10 && countDistinct(1) == 1);
    assert(fewestOperations(1) == 0 && fewestOperations(10) == 3 && fewestOperations(27) == 3);
    assert(countStepping(1) == 9 && countStepping(2) == 26 && countStepping(3) == 75);
    assert(richestRoute({{1, -9, 1}, {1, -9, 1}, {1, 1, 1}}) == 5 && richestRoute({{-3}}) == -3);
    assert(largestSquare({"....", ".##.", ".##.", "...."}) == 1 && largestSquare({"..#.", "....", ".#.."}) == 2 && largestSquare({"##"}) == 0);
    assert(bestProfit({1, 2, 3, 0, 2}) == 3 && bestProfit({6, 1, 3, 2, 4, 7}) == 6 && bestProfit({5}) == 0);
    assert(longestZigzag({1, 17, 5, 10, 13, 15, 10, 5, 16, 8}) == 7 && longestZigzag({3, 3}) == 1);
    assert(cheapestSplit({4, 1, 2, 6, 3, 5}, 3) == 149 && cheapestSplit({10, 1, 1, 10}, 2) == 242);
    assert(countFences(3, 2) == 6 && countFences(4, 2) == 10 && countFences(5, 3) == 180 && countFences(3, 1) == 0);
    puts("snippets ok");
}
