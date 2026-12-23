// Every domino joins neighbours, no cell is used twice, and every kept cell is used.
int main() {
    int R, C;
    Cell a, b;
    std::cin >> R >> C >> a.first >> a.second >> b.first >> b.second;
    --a.first; --a.second; --b.first; --b.second;
    std::vector<Domino> out;
    if (!solve(R, C, a, b, out)) { std::cout << "NO\n"; return 0; }
    std::set<Cell> used{a, b};
    bool good = static_cast<int>(out.size()) * 2 == R * C - 2;
    for (auto [x, y] : out) {
        good &= std::abs(x.first - y.first) + std::abs(x.second - y.second) == 1;
        for (Cell z : {x, y})
            good &= z.first >= 0 && z.first < R && z.second >= 0 && z.second < C && used.insert(z).second;
    }
    std::cout << (good ? "YES" : "BROKEN") << '\n';
}
