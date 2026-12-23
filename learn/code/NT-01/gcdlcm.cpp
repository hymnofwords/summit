// NT-01.04: facts about gcd and lcm, and what they are used for.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region euclid-steps]
// Euclid's algorithm, counting how many division steps it makes.
ll gcdSteps(ll a, ll b, int& steps) {
    steps = 0;
    while (b != 0) {
        ll r = a % b;
        a = b;
        b = r;
        ++steps;
    }
    return a;
}
// [endregion]

// [region lcm-capped]
// lcm(a, b), or -1 when it is larger than limit. Divide first, then check before multiplying.
ll lcmCapped(ll a, ll b, ll limit) {
    ll g = gcd(a, b);
    ll x = a / g;
    if (x > limit / b) return -1;
    return x * b;
}
// [endregion]

// [region gcd-differences]
// The largest m such that every number in the list leaves the same remainder when divided by m.
// It is the gcd of the differences from the first number. Returns 0 when all numbers are equal (any m works).
ll sameRemainderModulus(const vector<ll>& a) {
    ll g = 0;
    for (size_t i = 1; i < a.size(); ++i) g = gcd(g, llabs(a[i] - a[0]));
    return g;
}
// [endregion]

// [region jugs]
// Two jugs of sizes a and b, no marks. Which amounts z can be left in one jug after pouring?
// z is reachable exactly when z is a multiple of gcd(a, b) and z <= max(a, b).
bool canMeasure(ll a, ll b, ll z) { return z <= max(a, b) && z % gcd(a, b) == 0; }
// [endregion]

// [region reduce-fraction]
// Reduce a fraction p / q to lowest terms and make the denominator positive.
pair<ll, ll> reduceFraction(ll p, ll q) {
    ll g = gcd(llabs(p), llabs(q));
    p /= g;
    q /= g;
    if (q < 0) { p = -p; q = -q; }
    return {p, q};
}
// [endregion]

// Reference answers by brute force for the jug rule: explore every state of the two jugs.
bool jugsBrute(int a, int b, int z) {
    set<pair<int, int>> seen = {{0, 0}};
    queue<pair<int, int>> todo;
    todo.push({0, 0});
    while (!todo.empty()) {
        auto [x, y] = todo.front();
        todo.pop();
        if (x == z || y == z) return true;
        int toB = min(x, b - y), toA = min(y, a - x);
        vector<pair<int, int>> next = {{a, y}, {x, b}, {0, y}, {x, 0}, {x - toB, y + toB}, {x + toA, y - toA}};
        for (auto s : next)
            if (seen.insert(s).second) todo.push(s);
    }
    return false;
}

int main() {
    cout << "Euclid on consecutive Fibonacci numbers is the slowest case for its size.\n\n| a | b | gcd | steps | digits of a |\n|---:|---:|---:|---:|---:|\n";
    vector<ll> fib = {1, 1};
    while (fib.size() < 80) fib.push_back(fib[fib.size() - 1] + fib[fib.size() - 2]);
    for (int k : {10, 20, 40, 60, 80}) {
        int steps;
        ll g = gcdSteps(fib[k - 1], fib[k - 2], steps);
        assert(g == 1);
        cout << "| " << fib[k - 1] << " | " << fib[k - 2] << " | " << g << " | " << steps << " | " << to_string(fib[k - 1]).size() << " |\n";
    }
    int worst = 0;
    mt19937_64 rng(3);
    for (int t = 0; t < 20000; ++t) {
        ll a = 1 + rng() % 1000000000000000000LL, b = 1 + rng() % 1000000000000000000LL;
        int steps;
        gcdSteps(a, b, steps);
        worst = max(worst, steps);
    }
    cout << "\nThe largest number of steps seen on 20000 random pairs up to 10^18 was " << worst << ".\n\n";
    assert(worst < 100);

    // Facts, checked on all small pairs.
    for (ll a = 1; a <= 120; ++a)
        for (ll b = 1; b <= 120; ++b) {
            ll g = gcd(a, b);
            assert(g * lcm(a, b) == a * b);
            assert(gcd(a, b + 7 * a) == g);                      // add a multiple of a to b
            assert(gcd(3 * a, 3 * b) == 3 * g);
            assert(gcd(a, b) == gcd(b, a % b));
            assert(gcd(a, a + 1) == 1);
            assert(gcd(a, a + b) == gcd(a, b));
            assert(a % g == 0 && b % g == 0);
            assert(gcd(a / g, b / g) == 1);
            // gcd divides every combination x * a + y * b
            for (ll x = -3; x <= 3; ++x)
                for (ll y = -3; y <= 3; ++y) assert((x * a + y * b) % g == 0);
        }
    cout << "gcd and lcm facts hold for every pair in 1..120: g * lcm = a * b, gcd(a, b + k * a) = g, gcd(a, a + 1) = 1, and more.\n\n";

    // The values that gcd * x + ... can reach are exactly the multiples of g.
    {
        ll a = 12, b = 18;
        set<ll> reach;
        for (ll x = -20; x <= 20; ++x)
            for (ll y = -20; y <= 20; ++y) reach.insert(x * a + y * b);
        for (ll v = -30; v <= 30; ++v) assert((reach.count(v) == 1) == (v % 6 == 0));
        cout << "With steps of 12 and 18 in either direction, the reachable positions near 0 are exactly the multiples of 6.\n\n";
    }

    cout << "Largest m such that all the numbers leave the same remainder.\n\n| numbers | gcd of differences | remainder |\n|---|---:|---:|\n";
    for (vector<ll> a : vector<vector<ll>>{{17, 29, 41}, {10, 25, 40, 100}, {5, 5, 5}, {7, 22}}) {
        ll g = sameRemainderModulus(a);
        string list;
        for (ll x : a) list += (list.empty() ? "" : ", ") + to_string(x);
        string rem = g == 0 ? "any m" : to_string(a[0] % g);
        if (g > 0) for (ll x : a) assert(x % g == a[0] % g);
        cout << "| " << list << " | " << (g == 0 ? "0" : to_string(g)) << " | " << rem << " |\n";
    }
    mt19937 r2(8);
    for (int t = 0; t < 500; ++t) {
        int n = 2 + r2() % 4;
        vector<ll> a(n);
        for (ll& x : a) x = r2() % 60;
        ll best = 0;
        for (ll m = 1; m <= 60; ++m) {
            bool ok = true;
            for (ll x : a) ok = ok && x % m == a[0] % m;
            if (ok) best = m;
        }
        ll g = sameRemainderModulus(a);
        if (g == 0) assert(best == 60);                       // everything equal: every m works, the search stops at 60
        else assert(best == min<ll>(g, 60) || (g > 60 && best == 60));
    }
    cout << "\nThe gcd of differences matched a search over every m up to 60 on 500 random lists.\n\n";

    cout << "Pouring with two jugs.\n\n| jugs | wanted | possible by the rule | possible by search |\n|---|---:|:---:|:---:|\n";
    for (auto [a, b, z] : vector<tuple<int, int, int>>{{3, 5, 4}, {2, 6, 5}, {4, 6, 2}, {4, 6, 3}, {5, 7, 1}}) {
        assert(canMeasure(a, b, z) == jugsBrute(a, b, z));
        cout << "| " << a << " and " << b << " | " << z << " | " << (canMeasure(a, b, z) ? "yes" : "no") << " | " << (jugsBrute(a, b, z) ? "yes" : "no") << " |\n";
    }
    for (int a = 1; a <= 9; ++a)
        for (int b = 1; b <= 9; ++b)
            for (int z = 1; z <= 9; ++z) assert(canMeasure(a, b, z) == jugsBrute(a, b, z));
    cout << "\nThe rule matched the search for every pair of jugs up to 9 and every target up to 9.\n\n";

    cout << "lcm of 1..n grows fast.\n\n| n | lcm(1..n) |\n|---:|---:|\n";
    ll l = 1;
    int firstOver = 0;
    for (int n = 1; n <= 60; ++n) {
        ll next = lcmCapped(l, n, 1000000000000000000LL);
        if (next < 0) { firstOver = n; break; }
        l = next;
        if (n <= 10 || n == 20 || n >= 40) cout << "| " << n << " | " << l << " |\n";
    }
    cout << "\nlcm(1..n) first passes 10^18 at n = " << firstOver << ".\n\n";
    assert(firstOver == 43);
    assert(lcmCapped(1000000007LL, 1000000009LL, 1000000000000000000LL) == -1);
    assert(lcmCapped(6, 4, 100) == 12);
    assert(reduceFraction(6, -8) == make_pair(-3LL, 4LL) && reduceFraction(0, 5) == make_pair(0LL, 1LL));

    cout << "Reduced fractions.\n\n| fraction | lowest terms |\n|---|---|\n";
    for (auto [p, q] : vector<pair<ll, ll>>{{6, 8}, {-6, 8}, {6, -8}, {0, 5}, {9, 3}}) {
        auto [rp, rq] = reduceFraction(p, q);
        cout << "| " << p << " / " << q << " | " << rp << " / " << rq << " |\n";
    }
}
