#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> lab(n + 1);
    iota(lab.begin(), lab.end(), 0);
    int wasted = 0;
    while (m--) {
        int a, b;
        scanf("%d %d", &a, &b);
        if (lab[a] == lab[b]) { ++wasted; continue; }
        int from = lab[b], to = lab[a];
        for (int x = 1; x <= n; ++x) if (lab[x] == from) lab[x] = to;
    }
    set<int> s(lab.begin() + 1, lab.end());
    printf("%d %d\n", (int)s.size(), wasted);
}
