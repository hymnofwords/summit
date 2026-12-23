#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    unordered_map<string, int> count;
    for (int i = 0; i < n; ++i) { string w; cin >> w; ++count[w]; }
    pair<int, string> best = {0, ""};
    for (auto& [word, c] : count) if (c > best.first || (c == best.first && word < best.second)) best = {c, word};
    cout << best.second << " " << best.first << "\n";
}
