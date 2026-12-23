// The promise itself: nobody has more foes beside them than across.
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> g(n);
    for (int u, v; m--;) std::cin >> u >> v, g[u - 1].push_back(v - 1), g[v - 1].push_back(u - 1);
    std::vector<int> side = split(g);
    bool good = static_cast<int>(side.size()) == n;
    for (int v = 0; good && v < n; ++v) {
        int same = 0;
        for (int u : g[v]) same += side[u] == side[v];
        good = 2 * same <= static_cast<int>(g[v].size());
    }
    std::cout << (good ? "YES" : "BROKEN") << '\n';
}
