#include <bits/stdc++.h>
using namespace std;
using ll = long long;
vector<vector<ll>> C;
// [region subsets]
// first run: turn x (0 <= x < C(n, k)) into a set of k numbers from 0..n-1
vector<int> encodeSet(ll x, int n, int k) {
    vector<int> chosen;
    for (int v = n - 1; v >= 0 && k > 0; --v)
        if (x >= C[v][k]) x -= C[v][k], chosen.push_back(v), --k;   // skip all sets that avoid v
    return chosen;
}
// second run: the set arrives in any order
ll decodeSet(vector<int> chosen) {
    sort(chosen.rbegin(), chosen.rend());
    ll x = 0;
    int k = (int)chosen.size();
    for (int v : chosen) x += C[v][k--];
    return x;
}
// [endregion]
// [region cards]
// first run: five different cards 0..51 (suit = c / 13, rank = c % 13); hide one, order the other four
pair<int, vector<int>> hideCard(vector<int> hand) {
    sort(hand.begin(), hand.end());
    for (int a : hand)
        for (int b : hand) {
            int step = (b % 13 - a % 13 + 13) % 13;
            if (a / 13 != b / 13 || step < 1 || step > 6) continue;
            vector<int> rest;                         // a goes first, b is hidden
            for (int c : hand) if (c != a && c != b) rest.push_back(c);
            for (int i = 1; i < step; ++i) next_permutation(rest.begin(), rest.end());
            rest.insert(rest.begin(), a);
            return {b, rest};
        }
    return {-1, {}};                                  // cannot happen: five cards, four suits
}
// second run: four cards in order, name the hidden one
int nameCard(const vector<int>& shown) {
    vector<int> rest(shown.begin() + 1, shown.end()), sorted = rest;
    sort(sorted.begin(), sorted.end());
    int step = 1;
    while (sorted != rest) next_permutation(sorted.begin(), sorted.end()), ++step;
    return shown[0] / 13 * 13 + (shown[0] % 13 + step) % 13;
}
// [endregion]
int main() {
    C.assign(41, vector<ll>(41, 0));
    for (int i = 0; i <= 40; ++i) for (int j = C[i][0] = 1; j <= i; ++j) C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
    ll x;
    int n, k;
    cin >> x >> n >> k;
    vector<int> chosen = encodeSet(x, n, k), hand(5);
    set<int> different(chosen.begin(), chosen.end());
    reverse(chosen.begin(), chosen.end());            // the courier mixes the set
    cout << ((int)different.size() == k ? decodeSet(chosen) : -1) << " ";
    for (int& c : hand) cin >> c;
    auto [hidden, shown] = hideCard(hand);
    cout << (find(hand.begin(), hand.end(), hidden) != hand.end() && nameCard(shown) == hidden ? "found" : "lost") << "\n";
}
