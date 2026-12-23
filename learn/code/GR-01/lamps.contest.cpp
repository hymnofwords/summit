// Lamp panel, contest version: the reachable patterns form a subspace, so only the rank of the buttons matters.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    // [region snippet]
    vector<int> basis;                                         // buttons that cannot be made from the earlier ones
    for (int i = 0; i < k; ++i) {
        char s[32];
        scanf("%s", s);
        int b = 0;
        for (int j = 0; j < n; ++j) if (s[j] == '1') b |= 1 << j;
        for (int x : basis) b = min(b, b ^ x);                 // remove what the basis can already make
        if (b) basis.push_back(b);
    }
    // [endregion]
    printf("%lld\n", 1LL << basis.size());
}
