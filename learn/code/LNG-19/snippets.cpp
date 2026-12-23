// Snippets for LNG-19 (Modern C++ for contest code). Every region is compiled and asserted by main().
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------- 01 auto
// [region auto-deduce]
// auto takes the type of the initialiser. It drops references and const, and keeps the exact integer type.
void autoDeduce() {
    auto a = 5;                    // int
    auto b = 5LL;                  // long long
    auto c = 5u;                   // unsigned int
    auto d = 2.5;                  // double
    auto e = 'x';                  // char
    auto f = 1 + 2LL;              // long long: the wider type wins
    auto g = 7 / 2;                // int 3: integer division happens before auto sees anything
    static_assert(is_same_v<decltype(a), int>);
    static_assert(is_same_v<decltype(b), long long>);
    static_assert(is_same_v<decltype(c), unsigned>);
    static_assert(is_same_v<decltype(d), double>);
    static_assert(is_same_v<decltype(e), char>);
    static_assert(is_same_v<decltype(f), long long>);
    assert(g == 3);
}
// [endregion]

// [region auto-ref]
// auto copies. auto& refers to the element. const auto& refers without allowing changes.
void autoRef(vector<string>& v) {
    for (auto s : v) s += "!";            // s is a copy of each string: v does not change
    for (auto& s : v) s += "?";           // s is the element itself: v changes
    for (const auto& s : v) (void)s.size();   // read only, no copy: the default for anything bigger than an int
}
// [endregion]

// [region auto-size-trap]
// size() is unsigned. Subtracting two sizes never goes below zero: it wraps round.
ll sizeGap(const vector<int>& a, const vector<int>& b) {
    auto wrong = a.size() - b.size();                         // size_t: 0 - 1 becomes 18446744073709551615
    auto right = (ll)a.size() - (ll)b.size();                 // signed: 0 - 1 is -1
    (void)wrong;
    return right;
}
// [endregion]

// [region auto-sum-trap]
// The type of a sum is the type of its start value.
ll sumInt(const vector<int>& a) {
    auto total = 0;                // int: this overflows once the sum passes 2147483647
    for (int x : a) total += x;
    return total;
}
ll sumLong(const vector<int>& a) {
    auto total = 0LL;              // long long: safe up to 9.2 * 10^18
    for (int x : a) total += x;
    return total;
}
// [endregion]

// [region auto-vecbool]
// vector<bool> hands out proxy objects, so auto copies the proxy, not a bool.
bool autoVecBool() {
    vector<bool> flags = {false, true, false};
    auto first = flags[0];                 // not a bool: a small helper object that points into the vector
    flags[0] = true;
    bool viaProxy = first;                 // reads the vector again: now true, not the false you saw at first
    bool snapshot = static_cast<bool>(flags[1]);
    (void)snapshot;
    return viaProxy;
}
// [endregion]

// ---------------------------------------------------------------- 02 range-for
// [region rf-copy-vs-ref]
// Three ways to loop. Only the middle one changes the vector.
ll rangeForSums(vector<int>& v) {
    for (auto x : v) x *= 2;                   // changes a copy: v is untouched
    for (auto& x : v) x *= 2;                  // changes the elements
    ll sum = 0;
    for (const auto& x : v) sum += x;          // read only
    return sum;
}
// [endregion]

// [region rf-2d]
// A grid: the outer loop needs a reference to each row, or the inner loop would change a copy.
void addToGrid(vector<vector<int>>& g, int delta) {
    for (auto& row : g)
        for (auto& cell : row) cell += delta;
}
// [endregion]

// [region rf-map]
// A map entry is pair<const Key, Value>: loop with auto& (or const auto&) to avoid a copy of every pair.
ll mapTotal(const map<string, int>& m) {
    ll total = 0;
    for (const auto& [name, qty] : m) total += qty + (ll)name.size();
    return total;
}
// [endregion]

// [region rf-init-stmt]
// C++20: an init-statement before the colon. It gives the loop its own counter.
vector<pair<int, int>> numbered(const vector<int>& v) {
    vector<pair<int, int>> out;
    for (int i = 0; const auto& x : v) out.push_back({i++, x});
    return out;
}
// [endregion]

// [region rf-views]
// C++20 ranges: a loop over a view that is not stored anywhere.
ll viewsDemo() {
    ll acc = 0;
    for (int i : views::iota(1, 5)) acc += i;                       // 1 2 3 4
    vector<int> v = {10, 20, 30};
    for (int x : views::reverse(v)) acc = acc * 100 + x;            // 30 20 10
    return acc;
}
// [endregion]

// [region rf-erase-safe]
// Erasing inside a range-for breaks the loop. Walk with an iterator and take the one erase() returns, or use erase_if.
void dropEven(vector<int>& v) {
    for (auto it = v.begin(); it != v.end();) {
        if (*it % 2 == 0) it = v.erase(it);
        else ++it;
    }
}
void dropOdd(vector<int>& v) { erase_if(v, [](int x) { return x % 2 != 0; }); }     // C++20
// [endregion]

// ---------------------------------------------------------------- 03 structured bindings
// [region sb-pair-tuple]
// One name per part, instead of .first, .second or get<2>().
tuple<int, string, double> makeTuple() { return {7, "seven", 7.5}; }
string unpack() {
    auto [n, word, x] = makeTuple();
    pair<int, int> p = {3, 4};
    auto [a, b] = p;
    return word + to_string(n + a + b) + (x > 7 ? "!" : "?");
}
// [endregion]

// [region sb-struct]
// Any plain struct works: the names follow the order of the members.
struct Edge {
    int from, to;
    ll cost;
};
ll totalCost(const vector<Edge>& edges) {
    ll sum = 0;
    for (const auto& [u, v, w] : edges) sum += w + (u == v ? 1 : 0);
    return sum;
}
// [endregion]

// [region sb-ref-write]
// With auto& the names are references: writing to them writes to the original.
void bumpAll(map<string, int>& m, vector<pair<int, int>>& v) {
    for (auto& [name, count] : m) count += (int)name.size();
    for (auto& [x, y] : v) swap(x, y);
}
// [endregion]

// [region sb-insert-result]
// insert() and try_emplace() return a pair: an iterator and a "was it new" flag.
int firstOrCount(map<string, int>& m, const string& key) {
    auto [it, fresh] = m.try_emplace(key, 0);
    ++it->second;
    return fresh ? 0 : it->second;
}
// [endregion]

// [region sb-tie]
// tie() unpacks into variables that already exist. It also builds a tuple of references for comparing.
bool lessByTwo(int a1, int b1, int a2, int b2) { return tie(a1, b1) < tie(a2, b2); }
void minMax(const vector<int>& v, int& lo, int& hi) {
    auto [mn, mx] = minmax_element(v.begin(), v.end());
    lo = *mn, hi = *mx;
}
void swapViaTie(int& a, int& b) { tie(a, b) = make_pair(b, a); }
// [endregion]

// ---------------------------------------------------------------- 04 lambdas
// [region lam-sort]
// A lambda is a function written at the place where it is used.
vector<string> byLengthThenAlpha(vector<string> v) {
    sort(v.begin(), v.end(), [](const string& a, const string& b) {
        if (a.size() != b.size()) return a.size() < b.size();
        return a < b;
    });
    return v;
}
// [endregion]

// [region lam-capture]
// [=] copies what the lambda uses, [&] refers to it, and mutable lets a copy be changed (the original never is).
struct CaptureResult {
    int byValue, byRef, original;
};
CaptureResult captureDemo() {
    int counter = 10;
    auto byValue = [counter]() mutable { return ++counter; };     // its own counter, starting at 10
    auto byRef = [&counter]() { return ++counter; };               // the real counter
    int a = byValue();      // 11
    a = byValue();          // 12 (the copy remembers between calls)
    int b = byRef();        // 11
    return {a, b, counter};
}
// [endregion]

// [region lam-recursive]
// A lambda cannot name itself. Pass it to itself (works in every C++ version from 14), or use std::function.
ll factorialLambda(int n) {
    auto fact = [](auto&& self, int k) -> ll { return k <= 1 ? 1 : k * self(self, k - 1); };
    return fact(fact, n);
}
ll sumToStdFunction(int n) {
    function<ll(int)> go = [&](int k) -> ll { return k == 0 ? 0 : k + go(k - 1); };
    return go(n);
}
// C++23 would allow "deducing this": [](this auto self, int k) { ... self(k - 1) ... }, but 20 is the common limit.
// [endregion]

// [region lam-init-capture]
// An init-capture creates a new name inside the lambda: handy for moving a big object in.
size_t initCapture() {
    vector<int> big(1000, 7);
    auto sizeLater = [data = std::move(big)]() { return data.size(); };      // big is now empty, data owns the numbers
    return sizeLater() + big.size();
}
// [endregion]

// [region lam-generic]
// auto parameters make a lambda a template: one lambda for ints, doubles, strings.
auto twice = [](const auto& x) { return x + x; };
// [endregion]

// [region lam-pq]
// A lambda as a comparator for a container needs its type: decltype.
int smallestLength(const vector<string>& words) {
    auto longerFirst = [](const string& a, const string& b) { return a.size() > b.size(); };
    priority_queue<string, vector<string>, decltype(longerFirst)> pq(longerFirst);
    for (const auto& w : words) pq.push(w);
    return (int)pq.top().size();
}
// [endregion]

// [region lam-dangling]
// A lambda that captures a local by reference must not outlive that local. Return it with a copy instead.
function<int()> makeCounter(int start) {
    return [start]() mutable { return start++; };           // [&start] here would point at a dead variable
}
// [endregion]

// ---------------------------------------------------------------- 05 templates and concepts
// [region tpl-function]
// One definition, many types. The compiler writes a separate copy for each type you use.
template <class T>
T largest(const vector<T>& v) {
    T best = v[0];
    for (const T& x : v) if (best < x) best = x;
    return best;
}
template <class T, class U>
auto addMixed(T a, U b) { return a + b; }            // the result type is whatever a + b is
// [endregion]

// [region tpl-struct]
// A template struct: the same code for sums of ints and for sums of long longs.
template <class T>
struct Accumulator {
    T total{};
    void add(T x) { total += x; }
};
// [endregion]

// [region tpl-concept]
// A concept names a requirement. A wrong type now gets a short error at the call.
template <class T>
concept Number = integral<T> || floating_point<T>;

template <Number T>
T squared(T x) { return x * x; }

template <class T>
requires totally_ordered<T>
T clampTo(T x, T lo, T hi) { return x < lo ? lo : (hi < x ? hi : x); }
// [endregion]

// [region tpl-variadic]
// A parameter pack: any number of arguments. The fold expression adds them all.
template <class... Args>
auto sumAll(Args... args) { return (args + ...); }
template <class... Args>
int countArgs(Args...) { return (int)sizeof...(Args); }
// [endregion]

// [region tpl-explicit]
// When no argument shows the type, name it: the template argument goes in angle brackets.
template <class T>
T parseAs(const string& s) {
    if constexpr (is_floating_point_v<T>) return (T)stold(s);
    else return (T)stoll(s);
}
// [endregion]

// ---------------------------------------------------------------- 06 constexpr
// [region ce-function]
// A constexpr function may be run by the compiler, and the result becomes part of the program.
constexpr ll factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }
static_assert(factorial(10) == 3628800);
static_assert(factorial(20) == 2432902008176640000LL);
// [endregion]

// [region ce-table]
// A table built while the program is compiled: no work at run time.
constexpr auto squares = [] {
    array<int, 32> t{};
    for (int i = 0; i < 32; ++i) t[i] = i * i;
    return t;
}();
static_assert(squares[31] == 961);
// [endregion]

// [region ce-sieve]
// A larger table: a prime sieve for numbers below 1000, checked by the compiler.
constexpr int PN = 1000;
constexpr auto isPrimeTable = [] {
    array<bool, PN> p{};
    for (int i = 2; i < PN; ++i) p[i] = true;
    for (int i = 2; i * i < PN; ++i)
        if (p[i]) for (int j = i * i; j < PN; j += i) p[j] = false;
    return p;
}();
constexpr int countPrimes() {
    int c = 0;
    for (int i = 0; i < PN; ++i) c += isPrimeTable[i];
    return c;
}
static_assert(countPrimes() == 168);
// [endregion]

// [region ce-const-vs-constexpr]
// const only promises "not changed". constexpr promises "known at compile time".
const int fromInput = []{ return 3; }();            // a const that could have come from run time
constexpr int knownNow = 4 * 5;                     // computed by the compiler
int arrayOfKnownSize() {
    int a[knownNow] = {};                           // legal: the size is a constant expression
    return (int)(sizeof a / sizeof a[0]) + fromInput;
}
// [endregion]

// [region ce-consteval]
// C++20: consteval forces compile time, and constinit makes a global initialised before main starts.
consteval int cube(int x) { return x * x * x; }
constinit int cubed = cube(5);
// [endregion]

// ---------------------------------------------------------------- 07 move semantics
// [region mv-swap-return]
// std::move says "I am done with this: you may take its insides". swap and return use it for you.
vector<int> makeBig(int n) {
    vector<int> v(n, 1);
    return v;                                // moved (or built in place): never copied
}
size_t moveVsCopy() {
    vector<int> a = makeBig(1000);
    vector<int> b = a;                       // a copy: both own 1000 numbers
    vector<int> c = std::move(a);            // a move: c takes the buffer, a is left empty
    swap(b, c);                              // swaps three pointers, copies no number
    return a.size() * 10 + (b.size() == 1000 && c.size() == 1000 ? 1 : 0);          // a is empty, b and c own 1000 each
}
// [endregion]

// [region mv-noexcept]
// A move constructor marked noexcept lets vector move its elements when it grows, instead of copying them.
struct Buffer {
    vector<int> data;
    Buffer() = default;
    explicit Buffer(size_t n) : data(n, 5) {}
    Buffer(const Buffer&) = default;
    Buffer(Buffer&&) noexcept = default;
    Buffer& operator=(const Buffer&) = default;
    Buffer& operator=(Buffer&&) noexcept = default;
};
static_assert(is_nothrow_move_constructible_v<Buffer>);
// [endregion]

// [region mv-by-value]
// Take by value and move: one function that is cheap for both temporaries and named objects.
struct Library {
    vector<string> titles;
    void add(string title) { titles.push_back(std::move(title)); }      // the caller's copy (or move) lands here
};
// [endregion]

// [region mv-moved-from]
// After a move the old object is valid but its contents are not defined. Assign to it before you use it again.
size_t afterMove() {
    string s(100, 'x');
    string t = std::move(s);
    s = "fresh";                       // allowed: assignment to a moved-from object
    return s.size() + t.size();
}
// [endregion]

// ---------------------------------------------------------------- 08 __int128
// [region i128-print]
// printf and cout do not know __int128: print it digit by digit.
using i128 = __int128;
using u128 = unsigned __int128;
string toString(i128 v) {
    if (v == 0) return "0";
    bool neg = v < 0;
    u128 u = neg ? -(u128)v : (u128)v;           // work on the unsigned value so the most negative number is safe
    string s;
    while (u > 0) { s += char('0' + (int)(u % 10)); u /= 10; }
    if (neg) s += '-';
    reverse(s.begin(), s.end());
    return s;
}
// [endregion]

// [region i128-mulmod]
// (a * b) % m for m up to 10^18: the product needs 120 bits.
ll mulmod(ll a, ll b, ll m) { return (ll)((i128)a * b % m); }
// [endregion]

// [region i128-overflow]
// Know whether a product fits before you trust it.
bool productFits(ll a, ll b, ll& out) { return !__builtin_mul_overflow(a, b, &out); }
i128 exactProduct(ll a, ll b) { return (i128)a * b; }
// [endregion]

// [region i128-parse]
// Reading a large number: use a string, then build the value.
i128 parse(const string& s) {
    i128 v = 0;
    for (char c : s) v = v * 10 + (c - '0');
    return v;
}
// [endregion]

// ---------------------------------------------------------------- 09 mt19937
// [region rng-seed]
// A generator seeded from the clock: different on every run. For debugging, use a fixed number instead.
mt19937_64 makeRng(bool fixedSeed) {
    if (fixedSeed) return mt19937_64(12345);
    return mt19937_64(chrono::steady_clock::now().time_since_epoch().count());
}
// [endregion]

// [region rng-range]
// A number in [lo, hi], fair for every value.
ll randomIn(mt19937_64& rng, ll lo, ll hi) { return uniform_int_distribution<ll>(lo, hi)(rng); }
// [endregion]

// [region rng-shuffle]
// shuffle needs your own generator: random_shuffle was removed from the language.
vector<int> shuffled(int n, mt19937_64& rng) {
    vector<int> v(n);
    iota(v.begin(), v.end(), 1);
    shuffle(v.begin(), v.end(), rng);
    return v;
}
// [endregion]

// [region rng-modulo-bias]
// rng() % k is not quite fair when k does not divide the range of rng(). uniform_int_distribution removes the bias.
unsigned smallBiasDemo(unsigned raw, unsigned k) { return raw % k; }
// [endregion]

// [region rng-hash-seed]
// A random start for a hash: the same idea as in the unordered_map section.
unsigned long long randomStart() {
    static const unsigned long long s = chrono::steady_clock::now().time_since_epoch().count();
    return s;
}
// [endregion]

// ---------------------------------------------------------------- 10 <bit>
// [region bit-basics]
// The C++20 <bit> header names the tricks that used to be compiler builtins.
struct BitFacts {
    int ones, leadingZeros, trailingZeros, width;
    bool power;
    unsigned ceil, floor;
};
BitFacts bitFacts(unsigned x) {                      // x > 0
    return {popcount(x), countl_zero(x), countr_zero(x), (int)bit_width(x), has_single_bit(x), bit_ceil(x), bit_floor(x)};
}
// [endregion]

// [region bit-lowbit]
// x & -x isolates the lowest set bit. Clearing it walks through the set bits one by one.
vector<int> setBits(unsigned mask) {
    vector<int> out;
    while (mask) {
        out.push_back(countr_zero(mask));            // position of the lowest set bit
        mask &= mask - 1;                            // clear it
    }
    return out;
}
unsigned lowestBit(unsigned x) { return x & (~x + 1); }
// [endregion]

// [region bit-submasks]
// Every submask of m, from m down to 0: each one is visited once.
vector<unsigned> submasks(unsigned m) {
    vector<unsigned> out;
    for (unsigned s = m;; s = (s - 1) & m) {
        out.push_back(s);
        if (s == 0) break;
    }
    return out;
}
// [endregion]

// [region bit-log2]
// floor(log2(x)) without floating point.
int floorLog2(unsigned long long x) { return (int)bit_width(x) - 1; }
int ceilLog2(unsigned long long x) { return x <= 1 ? 0 : (int)bit_width(x - 1); }
// [endregion]

// [region bit-rotate-gray]
unsigned rotateLeft8(unsigned char x, int s) { return rotl(x, s); }
unsigned grayCode(unsigned i) { return i ^ (i >> 1); }
// [endregion]

int main() {
    autoDeduce();
    vector<string> sv = {"a", "b"};
    autoRef(sv);
    assert(sv[0] == "a?" && sv[1] == "b?");
    assert(sizeGap({}, {1}) == -1);
    vector<int> big(3, 2000000000);
    assert(sumLong(big) == 6000000000LL);
    assert(autoVecBool() == true);

    vector<int> v = {1, 2, 3};
    assert(rangeForSums(v) == 12);
    vector<vector<int>> g = {{1, 2}, {3}};
    addToGrid(g, 10);
    assert(g[0][1] == 12 && g[1][0] == 13);
    map<string, int> mp = {{"ab", 5}, {"c", 1}};
    assert(mapTotal(mp) == 5 + 2 + 1 + 1);
    assert((numbered({7, 8}) == vector<pair<int, int>>{{0, 7}, {1, 8}}));
    assert(viewsDemo() == 10302010);
    vector<int> e = {1, 2, 3, 4, 5, 6};
    dropEven(e);
    assert((e == vector<int>{1, 3, 5}));
    dropOdd(e);
    assert(e.empty());

    assert(unpack() == "seven14!");
    assert(totalCost({{1, 1, 5}, {1, 2, 7}}) == 5 + 1 + 7);
    map<string, int> mm = {{"xyz", 1}};
    vector<pair<int, int>> pv = {{1, 2}};
    bumpAll(mm, pv);
    assert(mm["xyz"] == 4 && pv[0].first == 2 && pv[0].second == 1);
    map<string, int> cm;
    assert(firstOrCount(cm, "k") == 0 && firstOrCount(cm, "k") == 2);
    assert(lessByTwo(1, 5, 2, 0) && !lessByTwo(2, 1, 2, 1));
    int lo, hi;
    minMax({4, 9, -2}, lo, hi);
    assert(lo == -2 && hi == 9);
    int p = 1, q = 2;
    swapViaTie(p, q);
    assert(p == 2 && q == 1);

    assert((byLengthThenAlpha({"bb", "a", "ab", "c"}) == vector<string>{"a", "c", "ab", "bb"}));
    auto cr = captureDemo();
    assert(cr.byValue == 12 && cr.byRef == 11 && cr.original == 11);
    assert(factorialLambda(10) == 3628800 && sumToStdFunction(100) == 5050);
    assert(initCapture() == 1000);
    assert(twice(21) == 42 && twice(string("ab")) == "abab" && twice(1.5) == 3.0);
    assert(smallestLength({"aaa", "b", "cc"}) == 1);
    auto ctr = makeCounter(5);
    assert(ctr() == 5 && ctr() == 6);

    assert(largest(vector<int>{3, 9, 2}) == 9 && largest(vector<string>{"b", "z", "a"}) == "z");
    assert(addMixed(1, 2.5) == 3.5);
    Accumulator<ll> acc;
    acc.add(2000000000);
    acc.add(2000000000);
    assert(acc.total == 4000000000LL);
    assert(squared(7) == 49 && squared(1.5) == 2.25);
    assert(clampTo(15, 0, 10) == 10 && clampTo(string("m"), string("a"), string("f")) == "f");
    assert(sumAll(1, 2, 3) == 6 && sumAll(1.5, 2) == 3.5 && countArgs(1, "x", 2.0) == 3);
    assert(parseAs<int>("42") == 42 && parseAs<double>("2.5") == 2.5);

    assert(squares[5] == 25 && isPrimeTable[997] && !isPrimeTable[999]);
    assert(arrayOfKnownSize() == 23);
    assert(cubed == 125);

    assert(moveVsCopy() == 1);
    {
        vector<int> a = makeBig(10);
        vector<int> b = a;
        vector<int> c = std::move(a);
        assert(a.empty() && b.size() == 10 && c.size() == 10);
    }
    Library lib;
    string t = "Dune";
    lib.add(t);
    lib.add("Emma");
    assert(lib.titles.size() == 2 && t == "Dune");
    assert(afterMove() == 5 + 100);
    vector<Buffer> bufs;
    for (int i = 0; i < 5; ++i) bufs.emplace_back(3);
    assert(bufs.size() == 5 && bufs[4].data.size() == 3);

    assert(toString(0) == "0" && toString(-123) == "-123");
    assert(toString((i128)1000000000000000000LL * 1000000000000000000LL) == "1" + string(36, '0'));
    assert(mulmod(999999999999999999LL, 999999999999999999LL, 1000000000000000000LL) == 1);
    ll out;
    assert(!productFits(4000000000LL, 4000000000LL, out) && productFits(3, 4, out) && out == 12);
    assert(toString(exactProduct(4000000000LL, 4000000000LL)) == "16000000000000000000");
    assert(toString(parse("123456789012345678901234567890")) == "123456789012345678901234567890");

    auto r1 = makeRng(true), r2 = makeRng(true);
    assert(r1() == r2());
    for (int i = 0; i < 100; ++i) { ll x = randomIn(r1, -3, 3); assert(-3 <= x && x <= 3); }
    auto sh = shuffled(8, r1);
    sort(sh.begin(), sh.end());
    assert(sh.front() == 1 && sh.back() == 8);
    assert(smallBiasDemo(10, 4) == 2);
    assert(randomStart() == randomStart());

    auto f = bitFacts(40);
    assert(f.ones == 2 && f.leadingZeros == 26 && f.trailingZeros == 3 && f.width == 6 && !f.power && f.ceil == 64 && f.floor == 32);
    assert((setBits(0b101001) == vector<int>{0, 3, 5}) && lowestBit(40) == 8);
    assert((submasks(0b101) == vector<unsigned>{5, 4, 1, 0}));
    assert(floorLog2(1) == 0 && floorLog2(1000) == 9 && ceilLog2(1000) == 10 && ceilLog2(1024) == 10 && ceilLog2(1) == 0);
    assert(rotateLeft8(0b10000001, 1) == 0b00000011 && grayCode(3) == 2);
    puts("snippets ok");
}
