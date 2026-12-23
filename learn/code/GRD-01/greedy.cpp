// GRD-01.02: take the best choice now and never take it back.
#include <bits/stdc++.h>
using namespace std;

// [region fewest-coins]
// Fewest coins for `target`, always taking the largest coin that still fits. Right for coin sets such as
// 1, 5, 10, 25, and wrong for some other sets (see GRD-01.07). `coins` must be sorted from largest to smallest.
int greedyCoins(const vector<int>& coins, int target) {
    int used = 0;
    for (int coin : coins) {
        used += target / coin;                       // as many of this coin as fit
        target %= coin;
    }
    return target == 0 ? used : -1;
}
// [endregion]

// [region fractional-bag]
// A bag holds `capacity` kilos. Items can be cut: take part of the last one. Best value: best value per kilo first.
struct Item { double kilos, value; };

double bestBagValue(vector<Item> items, double capacity) {
    sort(items.begin(), items.end(), [](const Item& a, const Item& b) { return a.value * b.kilos > b.value * a.kilos; });
    double total = 0;
    for (const Item& it : items) {
        double take = min(it.kilos, capacity);       // all of it, or whatever room is left
        total += it.value * (take / it.kilos);
        capacity -= take;
        if (capacity <= 0) break;
    }
    return total;
}
// [endregion]

// [region fuel-stops]
// A car drives from 0 to `road` km. A full tank lasts `range` km, and it starts full. Stations stand at the given
// distances. Fewest refuels, or -1. Greedy: drive as far as possible, refuel at the farthest station in reach.
int fewestRefuels(vector<int> stations, int range, int road) {
    sort(stations.begin(), stations.end());
    int position = 0, count = 0;
    size_t i = 0;
    while (position + range < road) {
        int best = -1;
        while (i < stations.size() && stations[i] <= position + range) best = stations[i++];   // farthest in reach
        if (best <= position) return -1;             // no station further on: stuck
        position = best;
        ++count;
    }
    return count;
}
// [endregion]

static int bruteCoins(const vector<int>& coins, int target) {
    vector<int> best(target + 1, INT_MAX);
    best[0] = 0;
    for (int t = 1; t <= target; ++t)
        for (int c : coins)
            if (c <= t && best[t - c] != INT_MAX) best[t] = min(best[t], best[t - c] + 1);
    return best[target] == INT_MAX ? -1 : best[target];
}

int main() {
    vector<int> coins = {25, 10, 5, 1};
    cout << "coins 25 10 5 1\n\n| amount | greedy coins | best possible |\n|---:|---:|---:|\n";
    bool allSame = true;
    for (int t = 1; t <= 100; ++t) allSame &= greedyCoins(coins, t) == bruteCoins(coins, t);
    for (int t : {6, 30, 41, 99}) cout << "| " << t << " | " << greedyCoins(coins, t) << " | " << bruteCoins(coins, t) << " |\n";
    cout << "\ngreedy equals the best possible for every amount from 1 to 100: " << (allSame ? "yes" : "no") << "\n\n";
    assert(allSame);

    vector<Item> items = {{10, 60}, {20, 100}, {30, 120}};
    cout << "items (kilos, value): (10,60) (20,100) (30,120); bag holds 50 kilos\n\n| item | value per kilo | taken |\n|---|---:|---:|\n";
    double room = 50, total = 0;
    vector<Item> ordered = items;
    sort(ordered.begin(), ordered.end(), [](const Item& a, const Item& b) { return a.value * b.kilos > b.value * a.kilos; });
    for (auto& it : ordered) {
        double take = min(it.kilos, room);
        cout << "| (" << it.kilos << "," << it.value << ") | " << it.value / it.kilos << " | " << take << " kilos |\n";
        total += it.value * take / it.kilos;
        room -= take;
    }
    cout << "\nbest value: " << total << "\n\n";
    assert(fabs(bestBagValue(items, 50) - total) < 1e-9 && fabs(total - 240) < 1e-9);

    vector<int> stations = {40, 10, 70, 100, 25, 60, 85};
    int range = 40, road = 140;
    cout << "road 140 km, range 40 km, stations at 10 25 40 60 70 85 100\n\n| refuel number | stop at | the tank then reaches |\n|---:|---:|---:|\n";
    vector<int> sorted = stations;
    sort(sorted.begin(), sorted.end());
    int position = 0, count = 0;
    size_t i = 0;
    while (position + range < road) {
        int best = -1;
        while (i < sorted.size() && sorted[i] <= position + range) best = sorted[i++];
        if (best <= position) break;
        position = best;
        cout << "| " << ++count << " | " << position << " | " << position + range << " |\n";
    }
    cout << "\nrefuels needed: " << fewestRefuels(stations, range, road) << "\n\n";
    assert(fewestRefuels(stations, range, road) == 3);
    assert(fewestRefuels({30}, 20, 50) == -1);
    assert(fewestRefuels({}, 60, 50) == 0);

    mt19937 rng(21);
    for (int t = 0; t < 400; ++t) {                  // compare with a search over all subsets of stations
        int n = rng() % 7, rg = 5 + rng() % 12, rd = 1 + rng() % 50;
        vector<int> st(n);
        for (int& x : st) x = 1 + rng() % (rd > 1 ? rd - 1 : 1);
        int best = INT_MAX;
        for (int mask = 0; mask < (1 << n); ++mask) {
            vector<int> chosen;
            for (int b = 0; b < n; ++b) if (mask >> b & 1) chosen.push_back(st[b]);
            sort(chosen.begin(), chosen.end());
            int pos = 0; bool ok = true;
            for (int s : chosen) { if (s - pos > rg) ok = false; pos = s; }
            if (rd - pos > rg) ok = false;
            if (ok) best = min(best, (int)chosen.size());
        }
        assert(fewestRefuels(st, rg, rd) == (best == INT_MAX ? -1 : best));
    }
    cout << "fuel greedy agrees with a search over all subsets of stations on 400 random roads\n";
}
