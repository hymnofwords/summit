#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, q;
    scanf("%d %d %d", &n, &m, &q);
    vector<int> lab(n + 1);
    iota(lab.begin(), lab.end(), 0);
    while (m--) {
        int a, b;
        scanf("%d %d", &a, &b);
        int from = lab[b], to = lab[a];
        for (int x = 1; x <= n; ++x) if (lab[x] == from) lab[x] = to;
    }
    while (q--) {
        int x;
        scanf("%d", &x);
        vector<int> v;
        for (int y = 1; y <= n; ++y) if (lab[y] == lab[x]) v.push_back(y);
        bool ok = true;
        for (size_t i = 1; i < v.size(); ++i) if (v[i] != v[i - 1] + 1) ok = false;
        puts(ok ? "YES" : "NO");
    }
}
