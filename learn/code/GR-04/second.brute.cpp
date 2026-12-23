// Brute force: which total prices can be reached exactly? Table over prices up to a bound.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> e(m);
    for (auto& x : e) cin >> x[0] >> x[1] >> x[2];
    const int B = 400;
    vector<vector<char>> reach(B + 1, vector<char>(n + 1, 0));
    reach[0][1] = 1;
    vector<int> found;
    for (int c = 0; c <= B; ++c) {
        if (reach[c][n]) found.push_back(c);
        for (auto& x : e) {
            if (c + x[2] <= B && reach[c][x[0]]) reach[c + x[2]][x[1]] = 1;
            if (c + x[2] <= B && reach[c][x[1]]) reach[c + x[2]][x[0]] = 1;
        }
    }
    cout << (found.size() >= 2 ? found[1] : -1) << "\n";
}
