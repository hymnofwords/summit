#include <bits/stdc++.h>
#include "record.hpp"
using namespace std;
int main() {
    const vector<int> a = {12, 40, 7, 33, 58, 21};
    auto play = [&](const vector<int>& order, bool print) {
        int asked = 0, last = -1;
        const int best = findMaximum(63, order, [&](int i, int y) {
            ++asked;
            const bool yes = a[i] > y;
            if (print && i != last) {
                cout << "| " << i + 1 << " | " << y << " | " << (yes ? "yes: measure it" : "no: skip") << " |\n";
                last = i;
            }
            return yes;
        });
        return pair{best, asked};
    };
    cout << "| item tested | record so far | first reply |\n|---|---|---|\n";
    auto [best, asked] = play({2, 0, 5, 1, 4, 3}, true);
    cout << "\nOrder 3 1 6 2 5 4 finds " << best << " in " << asked << " questions.\n\n";

    // Every one of the 720 orders.
    vector<int> order = {0, 1, 2, 3, 4, 5};
    map<int, int> histogram;
    int low = INT_MAX, high = 0;
    long long total = 0;
    do {
        const int q = play(order, false).second;
        low = min(low, q); high = max(high, q); total += q;
    } while (next_permutation(order.begin(), order.end()));
    cout << "Over all 720 orders: fewest " << low << ", most " << high << ", average " << fixed << setprecision(2) << total / 720.0 << ".\n\n";

    // Growing n: items sorted upwards in the hidden array, asked in the given order or shuffled.
    cout << "| n | in index order | shuffled (mean of 200 runs) | n + H(n) * 30 |\n|---|---|---|---|\n";
    mt19937 rng(21);
    for (int n : {10, 100, 1000, 10000}) {
        vector<int> v(n), o(n);
        for (int i = 0; i < n; ++i) v[i] = 1000 * (i + 1);
        iota(o.begin(), o.end(), 0);
        auto count = [&] {
            long long q = 0;
            findMaximum(1000000000, o, [&](int i, int y) { ++q; return v[i] > y; });
            return q;
        };
        const long long sorted = count();
        long long sum = 0;
        for (int t = 0; t < 200; ++t) { shuffle(o.begin(), o.end(), rng); sum += count(); }
        double harmonic = 0;
        for (int i = 1; i <= n; ++i) harmonic += 1.0 / i;
        cout << "| " << n << " | " << sorted << " | " << setprecision(0) << sum / 200.0 << " | " << n + harmonic * 30 << " |\n";
    }
}
