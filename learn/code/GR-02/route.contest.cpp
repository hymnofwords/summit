// Elevator route, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int L, a, b, u, d;
    scanf("%d %d %d %d %d", &L, &a, &b, &u, &d);
    // [region snippet]
    vector<int> parent(L + 1, 0), queue = {a};
    parent[a] = a;
    for (size_t head = 0; head < queue.size() && !parent[b]; ++head) {
        int x = queue[head];
        for (int y : {x - d, x + u})
            if (y >= 1 && y <= L && !parent[y]) { parent[y] = x; queue.push_back(y); }
    }
    vector<int> route;
    if (parent[b]) {
        for (int x = b; x != a; x = parent[x]) route.push_back(x);
        route.push_back(a);
        reverse(route.begin(), route.end());
    }
    // [endregion]
    if (route.empty()) { puts("-1"); return 0; }
    printf("%d\n", (int)route.size() - 1);
    for (size_t i = 0; i < route.size(); ++i) printf("%d%c", route[i], i + 1 < route.size() ? ' ' : '\n');
}
