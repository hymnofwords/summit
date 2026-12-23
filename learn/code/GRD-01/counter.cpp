// GRD-01.07: finding a counterexample fast. Try small cases against a slow, certain method.
#include <bits/stdc++.h>
using namespace std;

// [region greedy-by-value]
// A tempting rule for a bag with a weight limit and items that cannot be cut: take the most valuable item first
// (that fits), then the next most valuable, and so on.
struct Thing { int weight, value; };

int greedyByValue(vector<Thing> things, int limit) {
    sort(things.begin(), things.end(), [](const Thing& a, const Thing& b) { return a.value > b.value; });
    int total = 0;
    for (const Thing& t : things)
        if (t.weight <= limit) { limit -= t.weight; total += t.value; }
    return total;
}

// The slow certain method: try every subset (n is tiny).
int bestByAllSubsets(const vector<Thing>& things, int limit) {
    int n = things.size(), best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int weight = 0, value = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) { weight += things[i].weight; value += things[i].value; }
        if (weight <= limit) best = max(best, value);
    }
    return best;
}
// [endregion]

// [region coin-systems]
// For every coin system {1, a, b} with 1 < a < b <= 15, does "largest coin first" always give the fewest coins?
// Check every amount up to 60 against the best possible, found by a table.
bool greedyWorks(const vector<int>& coinsAscending, int maxAmount, int* firstFailure) {
    vector<int> best(maxAmount + 1, INT_MAX);
    best[0] = 0;
    for (int t = 1; t <= maxAmount; ++t)
        for (int c : coinsAscending)
            if (c <= t) best[t] = min(best[t], best[t - c] + 1);
    for (int t = 1; t <= maxAmount; ++t) {
        int rest = t, used = 0;
        for (int i = (int)coinsAscending.size() - 1; i >= 0; --i) { used += rest / coinsAscending[i]; rest %= coinsAscending[i]; }
        if (used != best[t]) { *firstFailure = t; return false; }
    }
    return true;
}
// [endregion]

int main() {
    mt19937 rng(41);
    int found = 0, tried = 0;
    vector<Thing> example;
    int exampleLimit = 0;
    for (int round = 0; round < 20000 && !found; ++round) {
        ++tried;
        int n = 1 + rng() % 4, limit = 3 + rng() % 8;
        vector<Thing> things(n);
        for (auto& t : things) t = {1 + (int)(rng() % 8), 1 + (int)(rng() % 9)};
        if (greedyByValue(things, limit) != bestByAllSubsets(things, limit)) { found = 1; example = things; exampleLimit = limit; }
    }
    assert(found);
    cout << "random search for a case where 'most valuable first' loses: found after " << tried << " small cases\n\n";
    cout << "weight limit " << exampleLimit << ", items (weight, value):";
    for (auto& t : example) cout << " (" << t.weight << "," << t.value << ")";
    cout << "\n\n| rule | total value |\n|---|---:|\n| most valuable first | " << greedyByValue(example, exampleLimit) << " |\n| best over all subsets | " << bestByAllSubsets(example, exampleLimit) << " |\n\n";

    vector<Thing> hand = {{6, 10}, {5, 8}, {5, 8}};
    cout << "a hand-made case: limit 10, items (6,10) (5,8) (5,8): most valuable first gives " << greedyByValue(hand, 10) << ", best is " << bestByAllSubsets(hand, 10) << "\n\n";
    assert(greedyByValue(hand, 10) == 10 && bestByAllSubsets(hand, 10) == 16);

    cout << "| coins | first amount where largest-first is not the fewest | what greedy gives | the best |\n|---|---:|---|---|\n";
    int failing = 0, total = 0, shown = 0;
    for (int a = 2; a <= 14; ++a)
        for (int b = a + 1; b <= 15; ++b) {
            ++total;
            int first = 0;
            if (!greedyWorks({1, a, b}, 60, &first)) {
                ++failing;
                if (shown < 4 && b <= 12) {
                    ++shown;
                    int rest = first, parts = 0;
                    string g, o;
                    vector<int> c = {b, a, 1};
                    for (int x : c) { while (rest >= x) { rest -= x; g += to_string(x) + "+"; ++parts; } }
                    g.pop_back();
                    vector<int> best(first + 1, INT_MAX), from(first + 1, 0);
                    best[0] = 0;
                    for (int t = 1; t <= first; ++t) for (int x : {1, a, b}) if (x <= t && best[t - x] + 1 < best[t]) { best[t] = best[t - x] + 1; from[t] = x; }
                    for (int t = first; t > 0; t -= from[t]) o += to_string(from[t]) + "+";
                    o.pop_back();
                    cout << "| 1, " << a << ", " << b << " | " << first << " | " << g << " | " << o << " |\n";
                }
            }
        }
    cout << "\n" << failing << " of the " << total << " coin systems {1, a, b} with b at most 15 fail for some amount up to 60\n";
    int dummy = 0;
    assert(greedyWorks({1, 5, 10, 25}, 200, &dummy));
    assert(!greedyWorks({1, 3, 4}, 60, &dummy) && dummy == 6);
}
