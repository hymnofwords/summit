// Two-colourings, teaching version: colour each group by a depth-first search and look for a clash.
// Input: n m, then m rivalries a b (loops and repeated pairs may appear).
// Output: the number of ways to give every person one of two colours so that no rivalry joins two people of the same colour,
// modulo 998244353.
#include <iostream>
#include <vector>
// [region solve]
const long long MOD = 998244353;
std::vector<std::vector<int>> adj;
std::vector<int> colour;                           // 0 = not coloured yet, otherwise 1 or 2
bool clash = false;

void paint(int v, int c) {
    colour[v] = c;
    for (int w : adj[v]) {
        if (colour[w] == 0) paint(w, 3 - c);       // a neighbour gets the other colour
        else if (colour[w] == c) clash = true;     // two rivals with the same colour: no valid colouring
    }
}

long long countColourings(int n) {
    long long ways = 1;
    for (int v = 1; v <= n; ++v)
        if (colour[v] == 0) {
            paint(v, 1);                           // the first colour of a group is free; the rest of the group is forced
            ways = ways * 2 % MOD;
        }
    return clash ? 0 : ways;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    adj.assign(n + 1, {});
    colour.assign(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    std::cout << countColourings(n) << "\n";
}
