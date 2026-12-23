#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    // breadth-first search forward from 1; no operation ever decreases a number, so values above n are useless
    vector<int> dist(n + 1, -1), queue = {1};
    dist[1] = 0;
    for (size_t h = 0; h < queue.size(); ++h) {
        int v = queue[h];
        for (long long w : {(long long)v + 1, 2LL * v, 3LL * v})
            if (w <= n && dist[w] < 0) { dist[w] = dist[v] + 1; queue.push_back((int)w); }
    }
    printf("%d\n", dist[n]);
}
