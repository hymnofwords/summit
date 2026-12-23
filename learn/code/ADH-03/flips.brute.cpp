#include <bits/stdc++.h>
using namespace std;
int main() {
    char buf[64];
    scanf("%s", buf);
    int n = strlen(buf), start = 0;
    for (int i = 0; i < n; ++i) start |= (buf[i] - '0') << i;
    vector<int> dist(1 << n, -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        if (x == 0) { printf("%d\n", dist[x]); return 0; }
        for (int i = 0; i + 1 < n; ++i) {
            int y = x ^ (3 << i);
            if (dist[y] < 0) { dist[y] = dist[x] + 1; q.push(y); }
        }
    }
    printf("-1\n");
}
