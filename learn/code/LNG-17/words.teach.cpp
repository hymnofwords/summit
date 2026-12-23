#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    map<string, int> count;
    for (int i = 0; i < n; ++i) { string w; cin >> w; ++count[w]; }
    string best;
    int most = 0;
    for (auto& [word, c] : count)                   // alphabetical order: the first word with a new maximum wins ties
        if (c > most) { most = c; best = word; }
    cout << best << " " << most << "\n";
}
