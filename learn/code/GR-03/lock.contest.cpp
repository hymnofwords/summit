// Combination lock, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int w, f;
    char buf[16];
    scanf("%d %s %d", &w, buf, &f);
    int target = atoi(buf), total = 1;
    for (int i = 0; i < w; ++i) total *= 10;
    vector<char> bad(total, 0);
    for (int i = 0; i < f; ++i) { scanf("%s", buf); bad[atoi(buf)] = 1; }
    // [region snippet]
    vector<int> dist(total, -1), q;
    if (!bad[0] && !bad[target]) { dist[0] = 0; q.push_back(0); }
    for (size_t head = 0; head < q.size(); ++head) {
        int s = q[head];
        for (int i = 0, p = 1; i < w; ++i, p *= 10)
            for (int turn : {1, 9}) {
                int t = s + ((s / p % 10 + turn) % 10 - s / p % 10) * p;
                if (!bad[t] && dist[t] < 0) dist[t] = dist[s] + 1, q.push_back(t);
            }
    }
    // [endregion]
    printf("%d\n", dist[target]);
}
