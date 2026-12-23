#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    while (q--) {
        int x, k;
        scanf("%d %d", &x, &k);
        vector<int> d;
        for (int i = 1; i <= x; ++i) if (x % i == 0) d.push_back(i);
        printf("%d\n", k <= (int)d.size() ? d[k - 1] : -1);
    }
}
