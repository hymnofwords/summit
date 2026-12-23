// Shortest round trip, teaching version.
// Input: n (2 <= n <= 12), then an n by n matrix: d[i][j] (1 <= d <= 1000) is the cost of going from city i to city j. The matrix need not be symmetric.
// Output: the least total cost of a tour that starts at city 0, visits every other city exactly once and returns to city 0.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

// [region solve]
int n, best = 1 << 30;
int d[12][12], cheapestIn[12];          // cheapestIn[v] = the cheapest edge that enters v from any other city

// "cost" is what has been paid so far, "boundRest" a lower bound for the rest of the tour:
// every remaining move enters a city that is not visited yet (or goes home to city 0), and costs at least cheapestIn of it.
void tour(int city, int visited, int cost, int boundRest) {
    if (visited == (1 << n) - 1) {
        best = std::min(best, cost + d[city][0]);
        return;
    }
    if (cost + boundRest >= best) return;                 // this branch cannot beat the best tour known
    // Try the nearest unvisited cities first: good tours are found early, which makes the bound sharper.
    std::vector<int> next;
    for (int v = 1; v < n; ++v) if (!(visited >> v & 1)) next.push_back(v);
    std::sort(next.begin(), next.end(), [&](int a, int b) { return d[city][a] < d[city][b]; });
    for (int v : next) tour(v, visited | 1 << v, cost + d[city][v], boundRest - cheapestIn[v]);
}
// [endregion]

int main() {
    std::cin >> n;
    for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) std::cin >> d[i][j];
    int bound = 0;
    for (int v = 0; v < n; ++v) {
        cheapestIn[v] = 1 << 30;
        for (int u = 0; u < n; ++u) if (u != v) cheapestIn[v] = std::min(cheapestIn[v], d[u][v]);
        bound += cheapestIn[v];                            // every city is entered once, city 0 when the tour comes home
    }
    tour(0, 1, 0, bound);
    std::cout << best << "\n";
}
