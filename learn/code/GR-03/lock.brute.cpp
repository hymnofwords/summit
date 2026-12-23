// Brute force: relax every move from every setting until no distance changes (Bellman-Ford style).
#include <bits/stdc++.h>
using namespace std;
int main() {
    int w, f;
    string target;
    cin >> w >> target >> f;
    int total = 1;
    for (int i = 0; i < w; ++i) total *= 10;
    set<string> bad;
    for (int i = 0; i < f; ++i) { string s; cin >> s; bad.insert(s); }
    auto name = [&](int x) { string s(w, '0'); for (int i = w - 1; i >= 0; --i) { s[i] = '0' + x % 10; x /= 10; } return s; };
    const int INF = 1e9;
    vector<int> d(total, INF);
    if (!bad.count(name(0))) d[0] = 0;
    for (bool changed = true; changed;) {
        changed = false;
        for (int x = 0; x < total; ++x) {
            if (d[x] == INF) continue;
            string s = name(x);
            for (int i = 0; i < w; ++i) for (int turn : {1, 9}) {
                string t = s;
                t[i] = '0' + (t[i] - '0' + turn) % 10;
                if (bad.count(t)) continue;
                int y = stoi(t);
                if (d[x] + 1 < d[y]) { d[y] = d[x] + 1; changed = true; }
            }
        }
    }
    int answer = bad.count(target) ? INF : d[stoi(target)];
    cout << (answer == INF ? -1 : answer) << "\n";
}
