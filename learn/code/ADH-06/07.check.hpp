// Each shown number is on its card, and no number is shown twice.
int main() {
    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> e(n);
    for (auto& [a, b] : e) std::cin >> a >> b, --a, --b;
    std::vector<int> up;
    if (!solve(e, up)) { std::cout << "NO\n"; return 0; }
    std::vector<int> count(n);
    bool good = static_cast<int>(up.size()) == n;
    for (int i = 0; good && i < n; ++i)
        good = (up[i] == e[i].first || up[i] == e[i].second) && ++count[up[i]] == 1;
    std::cout << (good ? "YES" : "BROKEN") << '\n';
}
