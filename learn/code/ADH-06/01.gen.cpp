#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int R = 1 + rng() % 3, C = 1 + rng() % 3;
    vector<string> g(R, string(C, '.'));
    if (rng() % 4) {                     // a wall that really was painted, sometimes then damaged
        for (int k = rng() % 7; k > 0; --k) {
            bool isRow = rng() % 2;
            int i = rng() % (isRow ? R : C);
            char ch = "AB"[rng() % 2];
            for (int j = 0; j < (isRow ? C : R); ++j) (isRow ? g[i][j] : g[j][i]) = ch;
        }
        if (rng() % 4 == 0) g[rng() % R][rng() % C] = ".AB"[rng() % 3];
    } else
        for (auto& row : g) for (char& ch : row) ch = ".AB"[rng() % 3];
    cout << R << ' ' << C << '\n';
    for (auto& row : g) cout << row << '\n';
}
