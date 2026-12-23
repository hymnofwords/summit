// Elevator presses, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int L, a, b, u, d;
    scanf("%d %d %d %d %d", &L, &a, &b, &u, &d);
    // [region snippet]
    vector<int> dist(L + 1, -1), queue = {a};
    dist[a] = 0;
    for (size_t head = 0; head < queue.size() && dist[b] < 0; ++head) {
        int x = queue[head];
        for (int y : {x + u, x - d})
            if (y >= 1 && y <= L && dist[y] < 0) { dist[y] = dist[x] + 1; queue.push_back(y); }
    }
    // [endregion]
    printf("%d\n", dist[b]);
}
