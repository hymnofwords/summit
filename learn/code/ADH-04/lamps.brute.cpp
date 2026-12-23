#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    string s;
    cin >> n >> s;
    set<string> seen;
    queue<string> q;
    seen.insert(s);
    q.push(s);
    while (!q.empty()) {
        string v = q.front(); q.pop();
        if (v.find('1') == string::npos) { puts("YES"); return 0; }
        for (int i = 0; i + 1 < n; ++i) {
            string w = v;
            w[i] ^= 1; w[i + 1] ^= 1;                        // '0' ^ 1 = '1' and '1' ^ 1 = '0'
            if (seen.insert(w).second) q.push(w);
        }
    }
    puts("NO");
}
