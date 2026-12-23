// A process and the quantity that it never changes.
#include <bits/stdc++.h>
using namespace std;

// [region jugs]
// Two jugs of size 6 and 9. A move fills a jug, empties a jug, or pours one into the other.
// Every state is a pair (amount in A, amount in B). Explore all states that can be reached.
set<pair<int, int>> reachable(int sizeA, int sizeB) {
    set<pair<int, int>> seen = {{0, 0}};
    queue<pair<int, int>> q;
    q.push({0, 0});
    while (!q.empty()) {
        auto [a, b] = q.front();
        q.pop();
        int pourAB = min(a, sizeB - b), pourBA = min(b, sizeA - a);
        vector<pair<int, int>> next = {{sizeA, b}, {a, sizeB}, {0, b}, {a, 0}, {a - pourAB, b + pourAB}, {a + pourBA, b - pourBA}};
        for (auto s : next)
            if (seen.insert(s).second) q.push(s);
    }
    return seen;
}
// [endregion]

long long plainPower(long long b, int e) {
    long long r = 1;
    for (int i = 0; i < e; ++i) r *= b;
    return r;
}

// [region power]
// Fast power with its invariant written as an assert:  result * base^exp == original^power  at the top of the loop.
long long power(long long original, int power) {
    long long result = 1, base = original;
    int exp = power;
    while (exp > 0) {
        assert(result * plainPower(base, exp) == plainPower(original, power));   // the invariant (small inputs only)
        if (exp % 2 == 1) result *= base;
        base *= base;
        exp /= 2;
    }
    return result;
}
// [endregion]

int main() {
    auto states = reachable(6, 9);
    set<int> amountsA, amountsB;
    bool allMultiplesOfThree = true;
    for (auto [a, b] : states) {
        amountsA.insert(a);
        amountsB.insert(b);
        if (a % 3 || b % 3) allMultiplesOfThree = false;
    }
    cout << "Jugs of 6 and 9: " << states.size() << " reachable states.\n\n";
    cout << "| | amounts that can occur |\n|---|---|\n";
    auto join = [](const set<int>& s) { string r; for (int x : s) r += (r.empty() ? "" : ", ") + to_string(x); return r; };
    cout << "| jug A | " << join(amountsA) << " |\n| jug B | " << join(amountsB) << " |\n\n";
    cout << "Every amount in every reachable state is a multiple of 3: " << (allMultiplesOfThree ? "yes" : "no") << ".\n";
    cout << "So 4 litres can never be measured.\n\n";
    bool ok = true;
    for (long long b = 0; b <= 6; ++b)
        for (int e = 0; e <= 12; ++e) {
            if (power(b, e) != plainPower(b, e)) ok = false;
        }
    cout << "power(b, e) agrees with plain multiplication for b = 0..6, e = 0..12: " << (ok ? "yes" : "no") << ".\n";
}
