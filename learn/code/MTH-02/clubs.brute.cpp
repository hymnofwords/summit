#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> m(n);
    for (auto& row : m) cin >> row;
    vector<array<int, 3>> triples;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            for (int k = j + 1; k < n; ++k) triples.push_back({i, j, k});
    sort(triples.begin(), triples.end());                // dictionary order, to be sure
    for (auto [i, j, k] : triples) {
        int ones = (m[i][j] == '1') + (m[j][k] == '1') + (m[i][k] == '1');
        if (ones == 3) { cout << i + 1 << " " << j + 1 << " " << k + 1 << " CLUB\n"; return 0; }
        if (ones == 0) { cout << i + 1 << " " << j + 1 << " " << k + 1 << " STRANGERS\n"; return 0; }
    }
    cout << "NONE\n";
}
