// n-1 roads, no road closes a loop (union-find), every degree as ordered.
int main() {
    int n;
    std::cin >> n;
    std::vector<int> d(n), have(n), boss(n);
    for (int& x : d) std::cin >> x;
    std::vector<Edge> out;
    if (!build(d, out)) { std::cout << "NO\n"; return 0; }
    for (int v = 0; v < n; ++v) boss[v] = v;
    auto find = [&](int v) { while (boss[v] != v) v = boss[v] = boss[boss[v]]; return v; };
    bool good = static_cast<int>(out.size()) == n - 1;
    for (auto [u, v] : out) {
        ++have[u], ++have[v];
        int a = find(u), b = find(v);
        good &= a != b;
        boss[a] = b;
    }
    std::cout << (good && have == d ? "YES" : "BROKEN") << '\n';
}
