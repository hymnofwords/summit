#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<int, 3>> r(n);
    for (auto& x : r) scanf("%d %d %d", &x[0], &x[1], &x[2]);
    while (m--) {
        int a, b;
        scanf("%d %d", &a, &b);
        bool have = false;
        int ba = 0, bb = 0;
        for (auto& x : r) {
            bool ge = x[0] > a || (x[0] == a && x[1] >= b);
            if (!ge) continue;
            if (!have || x[0] < ba || (x[0] == ba && x[1] < bb)) { have = true; ba = x[0]; bb = x[1]; }
        }
        if (!have) { puts("none"); continue; }
        ll s = 0;
        for (auto& x : r) if (x[0] == ba && x[1] == bb) s += x[2];
        printf("%d %d %lld\n", ba, bb, s);
    }
}
