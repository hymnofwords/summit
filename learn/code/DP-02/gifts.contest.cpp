// Gift boxes, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, C, F;
    scanf("%d %d %d", &n, &C, &F);
    // [region snippet]
    vector<vector<long long>> best(F + 1, vector<long long>(C + 1, 0));
    for (int i = 0; i < n; ++i) {
        int w, fr;
        long long v;
        scanf("%d %lld %d", &w, &v, &fr);
        for (int f = F; f >= fr; --f)
            for (int c = C; c >= w; --c) best[f][c] = max(best[f][c], best[f - fr][c - w] + v);
    }
    // [endregion]
    printf("%lld\n", best[F][C]);
}
