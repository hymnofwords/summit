#include <bits/stdc++.h>
using namespace std;
int main() {
    string start;
    for (int i = 0; i < 9; ++i) { int x; scanf("%d", &x); start += char('0' + x); }
    const string goal = "123456780";
    map<string, int> dist;
    queue<string> q;
    dist[start] = 0; q.push(start);
    while (!q.empty()) {
        string s = q.front(); q.pop();
        if (s == goal) { printf("%d\n", dist[s]); return 0; }
        int b = s.find('0');
        static const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        for (int d = 0; d < 4; ++d) {
            int r = b / 3 + dr[d], c = b % 3 + dc[d];
            if (r < 0 || r > 2 || c < 0 || c > 2) continue;
            string t = s; swap(t[b], t[r * 3 + c]);
            if (!dist.count(t)) { dist[t] = dist[s] + 1; q.push(t); }
        }
    }
    printf("-1\n");
}
