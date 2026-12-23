// Routes through a town, teaching version: count the routes from town 1 to each town going forwards, and from each town to town n going backwards.
// Input: n m c, then m lines a b (a one-way flight from a to b). The flights contain no cycle.
// Output: the number of routes from town 1 to town n that visit town c, modulo 998244353. Parallel flights count as different routes.
#include <iostream>
#include <vector>
const long long MOD = 998244353;
// [region solve]
// Kahn's algorithm, returning the towns so that every flight goes from an earlier town to a later one.
std::vector<int> flightOrder(int n, const std::vector<std::vector<int>>& out, std::vector<int> waiting) {
    std::vector<int> order;
    for (int v = 1; v <= n; ++v)
        if (waiting[v] == 0) order.push_back(v);
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : out[order[i]])
            if (--waiting[v] == 0) order.push_back(v);
    return order;
}

long long routesThrough(int n, int c, const std::vector<std::vector<int>>& out, const std::vector<int>& waiting) {
    std::vector<int> order = flightOrder(n, out, waiting);
    std::vector<long long> fromStart(n + 1, 0), toEnd(n + 1, 0);
    fromStart[1] = 1;
    for (int u : order)                                     // forwards: routes arriving at v = sum over flights u -> v
        for (int v : out[u]) fromStart[v] = (fromStart[v] + fromStart[u]) % MOD;
    toEnd[n] = 1;
    for (int i = n - 1; i >= 0; --i)                        // backwards: routes leaving u = sum over flights u -> v
        for (int v : out[order[i]]) toEnd[order[i]] = (toEnd[order[i]] + toEnd[v]) % MOD;
    return fromStart[c] * toEnd[c] % MOD;                   // any route through c splits into a first half and a second half
}
// [endregion]

int main() {
    int n, m, c;
    std::cin >> n >> m >> c;
    std::vector<std::vector<int>> out(n + 1);
    std::vector<int> waiting(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        out[a].push_back(b);
        ++waiting[b];
    }
    std::cout << routesThrough(n, c, out, waiting) << "\n";
}
