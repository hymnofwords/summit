#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m; scanf("%d %d", &n, &m);
    vector<array<int, 3>> e(m);
    for (auto& t : e) scanf("%d %d %d", &t[0], &t[1], &t[2]);
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool good = true;
        for (auto& t : e) if ((((mask >> (t[0] - 1)) & 1) ^ ((mask >> (t[1] - 1)) & 1)) != t[2]) { good = false; break; }
        if (good) { puts("YES"); return 0; }
    }
    puts("NO");
}
