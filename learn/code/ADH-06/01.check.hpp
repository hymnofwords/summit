// Replays a painting order on a bare wall and compares it with the wanted wall.
int main() {
    int R, C;
    std::cin >> R >> C;
    std::vector<std::string> g(R), made(R, std::string(C, '.'));
    for (auto& row : g) std::cin >> row;
    std::vector<Op> ops;
    if (!solve(g, ops)) { std::cout << "NO\n"; return 0; }
    for (const Op& op : ops)
        for (int j = 0; j < (op.kind == 'R' ? C : R); ++j)
            (op.kind == 'R' ? made[op.line - 1][j] : made[j][op.line - 1]) = op.letter;
    std::cout << (made == g ? "YES" : "BROKEN") << '\n';
}
