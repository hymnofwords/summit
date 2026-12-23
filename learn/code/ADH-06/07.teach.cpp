#include <iostream>
#include <utility>
#include <vector>
using namespace std;

// [region solve]
// Card i carries numbers first and second (0..n-1). up[i] = the number to show.
bool solve(const vector<pair<int, int>>& card, vector<int>& up) {
    int n = static_cast<int>(card.size());
    vector<vector<int>> at(n);                  // cards that carry number v
    vector<int> degree(n, 0);                   // unused card sides showing v
    for (int i = 0; i < n; ++i) {
        auto [a, b] = card[i];
        at[a].push_back(i);
        at[b].push_back(i);                     // a == b gives two sides of one number
        ++degree[a];
        ++degree[b];
    }
    up.assign(n, -1);                           // -1 = card not used yet
    vector<bool> taken(n, false);               // number already shown
    vector<int> forced;
    auto give = [&](int card_id, int number) {
        up[card_id] = number;
        taken[number] = true;
        auto [a, b] = card[card_id];
        int other = a == number ? b : a;
        --degree[number];
        --degree[other];
        if (!taken[other] && degree[other] == 1) forced.push_back(other);
    };
    for (int v = 0; v < n; ++v) {
        if (degree[v] == 0) return false;       // nobody carries this number
        if (degree[v] == 1) forced.push_back(v);
    }
    auto drain = [&]() {                        // a number with one card left takes it
        while (!forced.empty()) {
            int v = forced.back();
            forced.pop_back();
            if (taken[v]) continue;
            if (degree[v] == 0) return false;   // its last card went elsewhere
            for (int i : at[v])
                if (up[i] < 0) { give(i, v); break; }
        }
        return true;
    };
    if (!drain()) return false;
    for (int v = 0; v < n; ++v) {               // only pure rings remain: choose one turn
        if (taken[v]) continue;
        if (degree[v] == 0) return false;
        for (int i : at[v])
            if (up[i] < 0) { give(i, v); break; }
        if (!drain()) return false;
    }
    return true;
}
// [endregion]

#ifndef NO_MAIN
// [region main]
int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> card(n);
    for (auto& [a, b] : card) { cin >> a >> b; --a; --b; }
    vector<int> up;
    if (!solve(card, up)) { cout << "NO\n"; return 0; }
    cout << "YES\n";
    for (int v : up) cout << v + 1 << ' ';
    cout << '\n';
}
// [endregion]
#endif
