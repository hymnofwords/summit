#include <bits/stdc++.h>
using namespace std;
// Eight lamps, three operations: flip 2..5, flip 4..7, flip 1..3.
int main() {
    int n = 8;
    vector<pair<int, int>> ops = {{2, 5}, {4, 7}, {1, 3}};
    vector<int> flip(n + 2, 0);
    for (auto [l, r] : ops) { flip[l] ^= 1; flip[r + 1] ^= 1; }
    cout << "| lamp | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |\n|---|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|\n| `flip` after the operations";
    for (int i = 1; i <= n; ++i) cout << " | " << flip[i];
    cout << " |\n| running XOR (lit?)";
    int s = 0, lit = 0;
    for (int i = 1; i <= n; ++i) { s ^= flip[i]; lit += s; cout << " | " << s; }
    cout << " |\n\nLit lamps: " << lit << ".\n";
}
