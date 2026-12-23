#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k; scanf("%d %d", &n, &k);
    vector<int> b(k, 0);
    for (int i = 0; i < k; ++i) { char s[32]; scanf("%s", s); for (int j = 0; j < n; ++j) if (s[j] == '1') b[i] |= 1 << j; }
    set<int> all;
    for (int mask = 0; mask < (1 << k); ++mask) { int x = 0; for (int i = 0; i < k; ++i) if (mask >> i & 1) x ^= b[i]; all.insert(x); }
    printf("%d\n", (int)all.size());
}
