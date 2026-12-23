#define NO_MAIN
#include "01.contest.cpp"
int main() {
    vector<string> g{"BAB", "AAA", "B.B"};
    g = {"ABB", "AAA", "AB."};
    g = {"CAB", "CAA", "CAB"};
    vector<Op> ops;
    bool ok = solve(g, ops);
    cout << "Wall rows: CAB / CAA / CAB. Answer: " << (ok ? "YES" : "NO") << ".\n\n";
    cout << "| Peeled | Line | Letter | Wall after peeling (- means removed) |\n|---|---|---|---|\n";
    vector<string> w = g;
    int n = 0;
    for (auto it = ops.rbegin(); it != ops.rend(); ++it) {
        for (int j = 0; j < 3; ++j) (it->kind == 'R' ? w[it->line - 1][j] : w[j][it->line - 1]) = '-';
        cout << "| " << ++n << " | " << (it->kind == 'R' ? "row " : "column ") << it->line << " | " << it->letter
             << " | " << w[0] << " / " << w[1] << " / " << w[2] << " |\n";
    }
}
