#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> c(n);
    for (int& x : c) scanf("%d", &x);
    int limit = 4 * c.back() + 5;
    for (int x = 1; x <= limit; ++x) {
        vector<int> dist(x + 1, -1);                         // breadth-first search over amounts: the first time we reach x is the fewest coins
        dist[0] = 0;
        queue<int> q;
        q.push(0);
        while (!q.empty() && dist[x] < 0) {
            int v = q.front(); q.pop();
            for (int coin : c) if (v + coin <= x && dist[v + coin] < 0) { dist[v + coin] = dist[v] + 1; q.push(v + coin); }
        }
        int greedy = 0, rest = x;
        for (int j = n - 1; j >= 0; --j) { greedy += rest / c[j]; rest %= c[j]; }
        if (greedy > dist[x]) { printf("%d\n", x); return 0; }
    }
    puts("-1");
}
