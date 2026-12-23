// Last dry crossing, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int h, w;
    scanf("%d %d", &h, &w);
    int N = h * w;
    vector<int> at(N + 1);
    for (int i = 0; i < N; ++i) {
        int d;
        scanf("%d", &d);
        at[d] = i;
    }
    // [region snippet]
    vector<int> p(N + 2);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    vector<char> dry(N, 0);
    int ans = 0;
    for (int d = N; d >= 1 && !ans; --d) {
        int cell = at[d], r = cell / w, c = cell % w;
        dry[cell] = 1;
        if (r == 0) p[find(cell)] = find(N);
        if (r == h - 1) p[find(cell)] = find(N + 1);
        for (int k = 0; k < 4; ++k) {
            int nr = r + (k == 0) - (k == 1), nc = c + (k == 2) - (k == 3);
            if (nr >= 0 && nr < h && nc >= 0 && nc < w && dry[nr * w + nc]) p[find(cell)] = find(nr * w + nc);
        }
        if (find(N) == find(N + 1)) ans = d - 1;
    }
    // [endregion]
    printf("%d\n", ans);
}
