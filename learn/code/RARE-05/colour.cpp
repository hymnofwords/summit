// Prints the degeneracy and checks the colouring it gives.
#include "peel.hpp"

int main() {
    std::vector<std::vector<int>> near = read_graph(true);
    Peel peel(near);
    int n = int(near.size());
    // [region colour]
    std::vector<int> colour(n, -1), used(n + 1, -1);
    for (int i = n - 1; i >= 0; --i) {  // put the vertices back, last removed first
        int v = peel.order[i];
        for (int to : near[v])
            if (colour[to] >= 0) used[colour[to]] = v;
        colour[v] = 0;
        while (used[colour[v]] == v) ++colour[v];
    }
    // [endregion]
    bool good = true;
    for (int v = 0; v < n; ++v) {
        good = good && colour[v] >= 0 && colour[v] <= peel.degeneracy;
        for (int to : near[v]) good = good && colour[v] != colour[to];
    }
    std::cout << peel.degeneracy << ' ' << (good ? "proper" : "BROKEN") << '\n';
}
