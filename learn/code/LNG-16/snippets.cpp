#include <bits/stdc++.h>
using namespace std;

// [region sum-to]
long long sumTo(int n) {                  // 1 + 2 + ... + n
    if (n == 0) return 0;                 // base case: nothing left to add
    return n + sumTo(n - 1);              // recursive case: hand a smaller job to a clone
}
// [endregion]

// [region digit-sum]
int digitSum(long long n) {               // n >= 0
    if (n < 10) return (int)n;            // base case: one digit
    return (int)(n % 10) + digitSum(n / 10);
}
// [endregion]

// [region gcd-rec]
long long gcd(long long a, long long b) { // Euclid: gcd(a, b) = gcd(b, a % b)
    if (b == 0) return a;
    return gcd(b, a % b);
}
// [endregion]

// [region hanoi-count]
long long hanoiMoves(int n) {             // fewest moves for n disks
    if (n == 0) return 0;                 // nothing to move
    return 2 * hanoiMoves(n - 1) + 1;     // move n-1 away, move the big disk, move n-1 back
}
// [endregion]

// [region factorial]
long long factorial(int n) {              // exact up to 20!
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}
// [endregion]

// [region fib-naive]
long long fibNaive(int n) {               // F(0) = 0, F(1) = 1
    if (n < 2) return n;
    return fibNaive(n - 1) + fibNaive(n - 2);
}
// [endregion]

// [region fib-memo]
long long fibMemo(int n, vector<long long>& memo) {   // memo starts as -1 everywhere
    if (n < 2) return n;
    if (memo[n] != -1) return memo[n];                // already known: no new calls
    return memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
}
// [endregion]

// [region power-fast]
long long powMod(long long a, long long e, long long m) {   // a^e mod m, m <= 1e9
    if (e == 0) return 1 % m;
    long long half = powMod(a, e / 2, m);                    // one call, half the exponent
    long long res = half * half % m;
    if (e % 2 == 1) res = res * (a % m) % m;
    return res;
}
// [endregion]

// [region power-slow]
long long powSlow(long long a, long long e, long long m) {  // e calls deep: only for tiny e
    if (e == 0) return 1 % m;
    return a % m * powSlow(a, e - 1, m) % m;
}
// [endregion]

// [region subsets]
void subsets(const vector<int>& item, int i, vector<int>& chosen, vector<vector<int>>& out) {
    if (i == (int)item.size()) { out.push_back(chosen); return; }   // every item decided
    subsets(item, i + 1, chosen, out);                              // leave item i out
    chosen.push_back(item[i]);                                      // take item i
    subsets(item, i + 1, chosen, out);
    chosen.pop_back();                                              // undo, so the caller sees what it had
}
// [endregion]

// [region subset-count]
int countSubsets(const vector<int>& item, int i, long long left) {  // subsets with sum exactly `left`
    if (i == (int)item.size()) return left == 0;
    return countSubsets(item, i + 1, left)                         // without item i
         + countSubsets(item, i + 1, left - item[i]);              // with item i
}
// [endregion]

// [region strings]
void strings(int len, int k, string& cur, vector<string>& out) {   // all strings over 'a'..'a'+k-1
    if ((int)cur.size() == len) { out.push_back(cur); return; }
    for (int c = 0; c < k; ++c) {
        cur.push_back((char)('a' + c));                            // choose a letter for this place
        strings(len, k, cur, out);
        cur.pop_back();                                            // and take it back
    }
}
// [endregion]

// [region strings-pruned]
void noRepeat(int len, int k, string& cur, vector<string>& out) {  // no two equal neighbours
    if ((int)cur.size() == len) { out.push_back(cur); return; }
    for (int c = 0; c < k; ++c) {
        char ch = (char)('a' + c);
        if (!cur.empty() && cur.back() == ch) continue;            // prune: never extend a bad prefix
        cur.push_back(ch);
        noRepeat(len, k, cur, out);
        cur.pop_back();
    }
}
// [endregion]

// [region sum-loop]
long long sumToLoop(int n) {
    long long s = 0;
    for (int i = 1; i <= n; ++i) s += i;
    return s;
}
// [endregion]

// [region gcd-loop]
long long gcdLoop(long long a, long long b) {      // the recursive call became "a, b = b, a % b"
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}
// [endregion]

// [region fib-loop]
long long fibLoop(int n) {                          // keep only the last two values
    long long a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        long long next = a + b;
        a = b;
        b = next;
    }
    return a;
}
// [endregion]

// [region depth-recursive]
vector<int> depthsRec(const vector<vector<int>>& child) {   // depth of every node, root 0
    vector<int> depth(child.size(), 0);
    function<void(int)> go = [&](int u) {
        for (int v : child[u]) { depth[v] = depth[u] + 1; go(v); }
    };
    go(0);
    return depth;
}
// [endregion]

// [region depth-stack]
vector<int> depthsLoop(const vector<vector<int>>& child) {  // the same, with our own stack
    vector<int> depth(child.size(), 0), todo{0};
    while (!todo.empty()) {
        int u = todo.back();
        todo.pop_back();
        for (int v : child[u]) { depth[v] = depth[u] + 1; todo.push_back(v); }
    }
    return depth;
}
// [endregion]

// [region mask-subsets]
int countSubsetsMask(const vector<int>& item, long long target) {   // the loop version of subsets
    int n = (int)item.size(), count = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {                    // each bit = take or leave
        long long sum = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) sum += item[i];
        count += sum == target;
    }
    return count;
}
// [endregion]

// [region peasant]
long long multiply(long long x, long long y) {     // x * y with only doubling, halving and adding
    if (x == 0) return 0;                          // base case
    long long prod = multiply(x / 2, y + y);       // half the multiplier, double the multiplicand
    if (x % 2 == 1) prod += y;                     // an odd x leaves one extra copy of y
    return prod;
}
// [endregion]

// [region sum-tail]
long long sumTail(int n, long long acc) {          // acc = the sum of everything above n so far
    if (n == 0) return acc;
    return sumTail(n - 1, acc + n);                // the call is the last thing the function does
}
// [endregion]

// [region combinations]
void choose(int n, int k, int next, vector<int>& cur, vector<vector<int>>& out) {   // k of 1..n, increasing
    if ((int)cur.size() == k) { out.push_back(cur); return; }
    for (int v = next; v <= n; ++v) {
        cur.push_back(v);
        choose(n, k, v + 1, cur, out);             // later picks must be larger: no repeats
        cur.pop_back();
    }
}
// [endregion]

int main() {
    assert(sumTo(0) == 0 && sumTo(5) == 15 && sumTo(5) == sumToLoop(5));
    assert(digitSum(0) == 0 && digitSum(9) == 9 && digitSum(1999) == 28);
    assert(gcd(18, 30) == 6 && gcd(7, 0) == 7 && gcd(0, 5) == 5 && gcd(18, 30) == gcdLoop(18, 30));
    assert(hanoiMoves(0) == 0 && hanoiMoves(1) == 1 && hanoiMoves(3) == 7 && hanoiMoves(20) == (1LL << 20) - 1);
    assert(factorial(0) == 1 && factorial(5) == 120 && factorial(20) == 2432902008176640000LL);
    assert(fibNaive(10) == 55 && fibLoop(10) == 55 && fibLoop(0) == 0 && fibLoop(90) == 2880067194370816120LL);
    vector<long long> memo(91, -1);
    assert(fibMemo(90, memo) == fibLoop(90));
    assert(powMod(2, 10, 1000) == 24 && powMod(5, 0, 1) == 0 && powMod(3, 1000000000000000000LL, 1000000007) == 246336683);
    assert(powSlow(2, 10, 1000) == 24);
    vector<vector<int>> all;
    vector<int> chosen;
    subsets({1, 2, 3}, 0, chosen, all);
    assert(all.size() == 8 && all.front().empty() && all.back() == (vector<int>{1, 2, 3}) && chosen.empty());
    assert(countSubsets({1, 2, 3, 4}, 0, 5) == 2 && countSubsets({}, 0, 0) == 1 && countSubsets({}, 0, 3) == 0);
    assert(countSubsets({3, 1, 4}, 0, 0) == 1 && countSubsetsMask({1, 2, 3, 4}, 5) == 2 && countSubsetsMask({}, 0) == 1);
    vector<string> s;
    string cur;
    strings(2, 3, cur, s);
    assert(s.size() == 9 && s[0] == "aa" && s[1] == "ab" && s[8] == "cc");
    s.clear();
    noRepeat(3, 2, cur, s);
    assert((s == vector<string>{"aba", "bab"}));
    s.clear();
    noRepeat(1, 3, cur, s);
    assert((s == vector<string>{"a", "b", "c"}));
    vector<vector<int>> tree{{1, 2}, {3}, {}, {}};
    assert((depthsRec(tree) == vector<int>{0, 1, 1, 2}) && depthsRec(tree) == depthsLoop(tree));
    assert(multiply(0, 9) == 0 && multiply(13, 7) == 91 && multiply(1000000000, 1000000000) == 1000000000000000000LL);
    assert(sumTail(5, 0) == 15 && sumTail(0, 0) == 0);
    vector<vector<int>> pick;
    vector<int> cur2;
    choose(4, 2, 1, cur2, pick);
    assert(pick.size() == 6 && pick.front() == (vector<int>{1, 2}) && pick.back() == (vector<int>{3, 4}));
    pick.clear();
    choose(3, 0, 1, cur2, pick);
    assert(pick.size() == 1 && pick[0].empty());
    cout << "snippets ok\n";
}
