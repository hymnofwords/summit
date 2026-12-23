#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// a move splits one pile into two piles of different sizes; the player who cannot move loses
vector<int> grundyTable(int n) {
    vector<int> g(n + 1, 0);
    for (int size = 3; size <= n; ++size) {
        vector<char> seen(size + 1, 0);
        for (int part = 1; 2 * part < size; ++part) {
            int value = g[part] ^ g[size - part];          // two independent games
            if (value <= size) seen[value] = 1;
        }
        while (seen[g[size]]) ++g[size];                   // smallest value not reachable
    }
    return g;
}
// [endregion]
int main() {
    int k;
    cin >> k;
    vector<int> pile(k);
    for (int& x : pile) cin >> x;
    auto g = grundyTable(*max_element(pile.begin(), pile.end()));
    int x = 0;
    for (int p : pile) x ^= g[p];
    cout << (x ? "first" : "second") << "\n";
}
