#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    string target = s;
    sort(target.begin(), target.end());
    map<string, int> dist;
    queue<string> q;
    dist[s] = 0;
    q.push(s);
    while (!q.empty()) {
        string v = q.front(); q.pop();
        if (v == target) { printf("%d\n", dist[v]); return 0; }
        for (size_t i = 0; i + 1 < v.size(); ++i) {
            string w = v;
            swap(w[i], w[i + 1]);
            if (!dist.count(w)) { dist[w] = dist[v] + 1; q.push(w); }
        }
    }
}
