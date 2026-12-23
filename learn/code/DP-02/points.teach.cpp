// Cheapest score, teaching version: knapsack on values. Each ticket has a cost (up to 10^9) and gives some points (small).
// Input: n, P, then n lines "cost points". Output: the least total cost to collect at least P points, or -1.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
// cheapest[j] = least cost to collect exactly j points, where every score above P is counted as P.
long long leastCost(int P, const vector<long long>& cost, const vector<int>& points) {
    const long long INF = 4000000000000000000LL;
    vector<long long> cheapest(P + 1, INF);
    cheapest[0] = 0;
    for (size_t i = 0; i < cost.size(); ++i)
        for (int j = P; j >= 0; --j)                        // downwards: each ticket is used at most once
            if (cheapest[j] < INF) {
                int to = min(P, j + points[i]);
                cheapest[to] = min(cheapest[to], cheapest[j] + cost[i]);
            }
    return cheapest[P] >= INF ? -1 : cheapest[P];
}
// [endregion]

int main() {
    int n, P;
    cin >> n >> P;
    vector<long long> cost(n);
    vector<int> points(n);
    for (int i = 0; i < n; ++i) cin >> cost[i] >> points[i];
    cout << leastCost(P, cost, points) << "\n";
}
