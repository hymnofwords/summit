#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    for (int i = 0; i < 9; ++i) {
        int x;
        cin >> x;
        s += (char)('0' + x);
    }
    unordered_map<string, int> d{{s, 0}};
    queue<string> q;
    q.push(s);
    while (!q.empty()) {
        string v = q.front();
        q.pop();
        if (v == "123456780") {
            cout << d[v] << "\n";
            return 0;
        }
        int z = v.find('0');
        for (int step : {1, -1, 3, -3}) {
            int at = z + step;
            if (at < 0 || at > 8 || (abs(step) == 1 && at / 3 != z / 3)) continue;
            string w = v;
            swap(w[z], w[at]);
            if (!d.count(w)) d[w] = d[v] + 1, q.push(w);
        }
    }
    cout << -1 << "\n";
}
