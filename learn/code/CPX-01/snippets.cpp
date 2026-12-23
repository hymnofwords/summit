// Every snippet shown in CPX-01 lives here, compiled with -Werror and checked by asserts.
#include <bits/stdc++.h>
using namespace std;

// [region count-loops]
long long linearSteps(long long n) {                     // one loop: n steps
    long long steps = 0;
    for (long long i = 1; i <= n; ++i) ++steps;
    return steps;
}
long long squareSteps(long long n) {                     // two full loops: n * n steps
    long long steps = 0;
    for (long long i = 1; i <= n; ++i)
        for (long long j = 1; j <= n; ++j) ++steps;
    return steps;
}
long long triangleSteps(long long n) {                   // j starts after i: n(n-1)/2 steps
    long long steps = 0;
    for (long long i = 1; i <= n; ++i)
        for (long long j = i + 1; j <= n; ++j) ++steps;
    return steps;
}
long long twoVariableSteps(long long n, long long m) {   // two different sizes: n * m steps
    long long steps = 0;
    for (long long i = 1; i <= n; ++i)
        for (long long j = 1; j <= m; ++j) ++steps;
    return steps;
}
// [endregion]

// [region count-log-loops]
long long halvingSteps(long long n) {                    // n, n/2, n/4, ... 1: about log2(n) steps
    long long steps = 0;
    for (long long i = n; i >= 1; i /= 2) ++steps;
    return steps;
}
long long doublingSteps(long long n) {                   // 1, 2, 4, ... up to n: the same count
    long long steps = 0;
    for (long long i = 1; i <= n; i *= 2) ++steps;
    return steps;
}
long long sqrtSteps(long long n) {                       // i * i <= n: about sqrt(n) steps
    long long steps = 0;
    for (long long i = 1; i * i <= n; ++i) ++steps;
    return steps;
}
long long doublingNestedSteps(long long n) {             // inner loop is 1, 2, 4, ...: 1 + 2 + 4 + ... < 2n
    long long steps = 0;
    for (long long i = 1; i <= n; i *= 2)
        for (long long j = 1; j <= i; ++j) ++steps;
    return steps;
}
// [endregion]

// [region phases]
long long phasesSteps(long long n) {                     // phases run one after another: n + n^2 + n
    long long steps = 0;
    for (long long i = 1; i <= n; ++i) ++steps;
    for (long long i = 1; i <= n; ++i)
        for (long long j = 1; j <= n; ++j) ++steps;
    for (long long i = 1; i <= n; ++i) ++steps;
    return steps;
}
// [endregion]

// [region recursion-calls]
long long callsLinear(int n) {                           // f(n) calls f(n - 1): n calls in all
    if (n == 1) return 1;
    return 1 + callsLinear(n - 1);
}
long long callsDouble(int n) {                           // g(n) calls g(n - 1) twice: 2^n - 1 calls
    if (n == 1) return 1;
    return 1 + 2 * callsDouble(n - 1);
}
long long callsHalving(long long n) {                    // h(n) calls h(n / 2) once: about log2(n) calls
    if (n <= 1) return 1;
    return 1 + callsHalving(n / 2);
}
// [endregion]

// [region closest-gap]
long long gapPairs(const vector<long long>& a) {         // O(n^2): look at every pair
    long long best = LLONG_MAX;
    for (size_t i = 0; i < a.size(); ++i)
        for (size_t j = i + 1; j < a.size(); ++j)
            best = min(best, llabs(a[i] - a[j]));
    return best;
}
long long gapSorted(vector<long long> a) {               // O(n log n): after sorting, the closest pair are neighbours
    sort(a.begin(), a.end());
    long long best = LLONG_MAX;
    for (size_t i = 1; i < a.size(); ++i) best = min(best, a[i] - a[i - 1]);
    return best;
}
// [endregion]

// [region scan-words]
int countWords(const string& s) {                        // a loop inside a loop, yet O(n): i never goes back
    int words = 0;
    size_t i = 0;
    while (i < s.size()) {
        while (i < s.size() && s[i] == ' ') ++i;         // skip spaces
        if (i == s.size()) break;
        ++words;
        while (i < s.size() && s[i] != ' ') ++i;         // skip the word
    }
    return words;
}
// [endregion]

// [region harmonic]
long long harmonicSteps(long long n) {                   // for each i, visit i, 2i, 3i, ... up to n
    long long steps = 0;
    for (long long i = 1; i <= n; ++i)
        for (long long j = i; j <= n; j += i) ++steps;
    return steps;
}
// [endregion]

// [region class-counters]
long long trialDivisionSteps(long long n) {              // O(sqrt n): try d = 2, 3, ... while d * d <= n
    long long steps = 0;
    for (long long d = 2; d * d <= n; ++d) {
        ++steps;
        if (n % d == 0) break;
    }
    return steps;
}
long long subsetCount(int n) {                           // O(2^n): every bit mask is one subset
    long long count = 0;
    for (long long mask = 0; mask < (1LL << n); ++mask) ++count;
    return count;
}
long long permutationCount(int n) {                      // O(n!): every order of 0..n-1
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    long long count = 0;
    do ++count; while (next_permutation(p.begin(), p.end()));
    return count;
}
long long mergeComparisons(vector<int>& a, int lo, int hi) {   // sorts a[lo, hi) and counts comparisons
    if (hi - lo < 2) return 0;
    int mid = (lo + hi) / 2;
    long long count = mergeComparisons(a, lo, mid) + mergeComparisons(a, mid, hi);
    vector<int> merged;
    int i = lo, j = mid;
    while (i < mid && j < hi) {
        ++count;                                         // one comparison per element placed
        merged.push_back(a[j] < a[i] ? a[j++] : a[i++]);
    }
    while (i < mid) merged.push_back(a[i++]);
    while (j < hi) merged.push_back(a[j++]);
    copy(merged.begin(), merged.end(), a.begin() + lo);
    return count;
}
// [endregion]

// [region largest-n]
enum Shape { LOG_N, SQRT_N, LINEAR, N_LOG_N, QUADRATIC, CUBIC, TWO_POWER, FACTORIAL };

long double stepsOf(Shape s, long double n) {            // how many steps a method of this shape takes
    switch (s) {
        case LOG_N:      return log2l(n);
        case SQRT_N:     return sqrtl(n);
        case LINEAR:     return n;
        case N_LOG_N:    return n * log2l(n);
        case QUADRATIC:  return n * n;
        case CUBIC:      return n * n * n;
        case TWO_POWER:  return powl(2, n);
        case FACTORIAL:  return tgammal(n + 1);
    }
    return 0;
}

long long largestN(Shape s, long double budget) {        // the biggest n whose steps still fit in the budget
    long long lo = 1, hi = 1000000000000000000LL;        // search 1 .. 10^18
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (stepsOf(s, (long double)mid) <= budget) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}
// [endregion]

// [region memory-sizes]
struct Loose { char a; int b; char c; };                 // padding after a and after c
struct Tight { int b; char a; char c; };                 // same fields, biggest first

static_assert(sizeof(int) == 4 && sizeof(long long) == 8 && sizeof(double) == 8 && sizeof(char) == 1);
static_assert(sizeof(Loose) == 12 && sizeof(Tight) == 8);

long long arrayBytes(long long cells, long long cellSize) { return cells * cellSize; }
bool fitsInMemory(long long bytes, long long limitMiB = 256) { return bytes <= limitMiB * 1024 * 1024; }
// [endregion]

// [region column-sums]
vector<long long> columnSumsSlow(const vector<vector<int>>& g) {   // walks down each column: jumps between rows
    int n = (int)g.size();
    vector<long long> sums(n, 0);
    for (int col = 0; col < n; ++col)
        for (int row = 0; row < n; ++row) sums[col] += g[row][col];
    return sums;
}
vector<long long> columnSumsFast(const vector<vector<int>>& g) {   // walks along each row: neighbours in memory
    int n = (int)g.size();
    vector<long long> sums(n, 0);
    for (int row = 0; row < n; ++row)
        for (int col = 0; col < n; ++col) sums[col] += g[row][col];
    return sums;
}
// [endregion]

// [region witness]
long long runnerF(long long n) { return 3 * n * n + 5 * n + 7; }   // the running time f(n)
long long fenceG(long long n) { return n * n; }                    // the shape g(n)

bool stayedBelowFence(long long c, long long from, long long to) { // is f(n) <= c * g(n) for every n in [from, to]?
    for (long long n = from; n <= to; ++n)
        if (runnerF(n) > c * fenceG(n)) return false;
    return true;
}
// [endregion]

// [region binary-counter]
long long counterFlips(int increments) {                 // total bit flips for that many +1 steps from 0
    vector<int> bit(64, 0);
    long long flips = 0;
    for (int step = 0; step < increments; ++step) {
        int i = 0;
        while (bit[i] == 1) { bit[i] = 0; ++flips; ++i; }
        bit[i] = 1;
        ++flips;
    }
    return flips;
}
// [endregion]

// [region doubling-moves]
long long growthMoves(int pushes) {                      // elements copied while a vector doubles its capacity
    long long moves = 0, capacity = 1, size = 0;
    for (int k = 0; k < pushes; ++k) {
        if (size == capacity) { moves += size; capacity *= 2; }
        ++size;
    }
    return moves;
}
// [endregion]

// [region merge-recurrence]
long long mergeSortSteps(long long n) {                  // T(n) = T(n/2) + T(n - n/2) + n, with T(1) = 0
    if (n <= 1) return 0;
    return mergeSortSteps(n / 2) + mergeSortSteps(n - n / 2) + n;
}
// [endregion]

// [region limit-band]
string methodFor(long long n) {                          // the slowest class that fits 10^8 steps at this n (rule of thumb)
    if (n <= 10) return "n!";
    if (n <= 20) return "2^n";
    if (n <= 500) return "n^3";
    if (n <= 5000) return "n^2";
    if (n <= 1000000) return "n log n";
    if (n <= 100000000) return "n";
    return "log n or a formula";
}
// [endregion]

int main() {
    assert(linearSteps(10) == 10 && squareSteps(10) == 100 && triangleSteps(10) == 45 && twoVariableSteps(3, 7) == 21);
    assert(triangleSteps(1000) == 1000LL * 999 / 2);
    assert(halvingSteps(1000) == 10 && doublingSteps(1000) == 10 && halvingSteps(1) == 1 && doublingSteps(1024) == 11);
    assert(sqrtSteps(1000) == 31 && sqrtSteps(1000000) == 1000);
    assert(doublingNestedSteps(1000) == 1023 && doublingNestedSteps(1024) == 2047 && doublingNestedSteps(1) == 1);
    for (long long n : {1LL, 7LL, 100LL, 5000LL}) assert(doublingNestedSteps(n) < 2 * n);
    assert(phasesSteps(10) == 120 && phasesSteps(1000) == 1002000);
    assert(callsLinear(10) == 10 && callsDouble(10) == 1023 && callsDouble(1) == 1 && callsHalving(1000) == 10);
    for (int n = 1; n <= 20; ++n) assert(callsDouble(n) == (1LL << n) - 1);
    assert(gapPairs({10, 3, 9, 20}) == 1 && gapSorted({10, 3, 9, 20}) == 1);
    assert(gapPairs({5, 5}) == 0 && gapSorted({5, 5}) == 0 && gapSorted({-4, 4}) == 8);
    assert(countWords("  hello  big world ") == 3 && countWords("") == 0 && countWords("    ") == 0 && countWords("a") == 1);
    assert(harmonicSteps(10) == 27);
    long long viaDivision = 0;
    for (long long i = 1; i <= 1000; ++i) viaDivision += 1000 / i;
    assert(harmonicSteps(1000) == viaDivision);
    assert(trialDivisionSteps(1000003) == 999 && trialDivisionSteps(1000) == 1);   // 1000003 is prime; 1000 = 2 * 500
    assert(subsetCount(10) == 1024 && permutationCount(5) == 120 && permutationCount(1) == 1);
    {
        mt19937 rng(7);
        vector<int> a(1000);
        for (int& x : a) x = (int)(rng() % 100000);
        vector<int> sorted = a;
        sort(sorted.begin(), sorted.end());
        long long cmp = mergeComparisons(a, 0, (int)a.size());
        assert(a == sorted);
        assert(cmp <= 1000 * 10 && cmp >= 1000 * 10 / 2);   // between (n log2 n) / 2 and n * ceil(log2 n)
    }
    assert(largestN(LINEAR, 1e8L) == 100000000LL && largestN(QUADRATIC, 1e8L) == 10000 && largestN(CUBIC, 1e8L) == 464);
    assert(largestN(TWO_POWER, 1e8L) == 26 && largestN(FACTORIAL, 1e8L) == 11);
    assert(largestN(N_LOG_N, 1e8L) > 4400000 && largestN(N_LOG_N, 1e8L) < 4700000);
    assert(largestN(SQRT_N, 1e8L) == 10000000000000000LL);
    assert(arrayBytes(10000000, 4) == 40000000 && fitsInMemory(arrayBytes(5000LL * 5000, 4)));
    assert(!fitsInMemory(arrayBytes(10000LL * 10000, 4)) && fitsInMemory(arrayBytes(10000LL * 10000, 1)));
    assert(sizeof(bitset<1000000>) == 125000);
    {
        mt19937 rng(11);
        vector<vector<int>> g(37, vector<int>(37));
        for (auto& row : g) for (int& x : row) x = (int)(rng() % 1000);
        assert(columnSumsSlow(g) == columnSumsFast(g));
    }
    assert(stayedBelowFence(4, 7, 100000) && !stayedBelowFence(4, 6, 100000) && !stayedBelowFence(3, 1, 100000));
    assert(runnerF(6) == 145 && 4 * fenceG(6) == 144 && runnerF(7) == 189 && 4 * fenceG(7) == 196);
    for (int k : {1, 2, 3, 16, 100, 1000}) assert(counterFlips(k) == 2LL * k - __builtin_popcountll(k));
    assert(growthMoves(10) == 15 && growthMoves(1000) == 1023 && growthMoves(1) == 0);
    for (int n : {10, 100, 1000, 100000}) assert(growthMoves(n) < 2LL * n);
    assert(mergeSortSteps(1024) == 1024LL * 10 && mergeSortSteps(8) == 24 && mergeSortSteps(1) == 0);
    assert(methodFor(10) == "n!" && methodFor(18) == "2^n" && methodFor(300) == "n^3" && methodFor(3000) == "n^2");
    assert(methodFor(200000) == "n log n" && methodFor(50000000) == "n" && methodFor(1000000000000000000LL) == "log n or a formula");
    cout << "snippets ok\n";
}
