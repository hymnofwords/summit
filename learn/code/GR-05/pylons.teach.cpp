// Pylons on a plane, teaching version: Prim in O(n^2) on the complete graph, with no heap and no edge list.
// Input: n, then n points x y. A cable between two pylons costs |x1 - x2| + |y1 - y2|.
// Output: the least total cable cost that connects all pylons.
#include <cstdlib>
#include <iostream>
#include <vector>
// [region solve]
long long cheapestCabling(const std::vector<long long>& x, const std::vector<long long>& y) {
    int n = x.size();
    const long long INF = 4e18;
    std::vector<long long> reach(n, INF);                   // reach[v] = cheapest cable from the network to pylon v
    std::vector<bool> inside(n, false);
    reach[0] = 0;
    long long total = 0;
    for (int round = 0; round < n; ++round) {
        int pick = -1;
        for (int v = 0; v < n; ++v)                         // the outside pylon that is cheapest to attach
            if (!inside[v] && (pick < 0 || reach[v] < reach[pick])) pick = v;
        inside[pick] = true;
        total += reach[pick];
        for (int v = 0; v < n; ++v) {                       // the new pylon may offer a cheaper cable to the others
            long long d = std::llabs(x[pick] - x[v]) + std::llabs(y[pick] - y[v]);
            if (!inside[v] && d < reach[v]) reach[v] = d;
        }
    }
    return total;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) std::cin >> x[i] >> y[i];
    std::cout << cheapestCabling(x, y) << "\n";
}
