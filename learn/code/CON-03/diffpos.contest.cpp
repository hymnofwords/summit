#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<long long> a(n), b(m);
    for (auto& x : a) scanf("%lld", &x);
    for (auto& x : b) scanf("%lld", &x);
    int common = min(n, m);
    for (int i = 0; i < common; ++i) {
        if (a[i] != b[i]) {
            printf("%d\n", i + 1);
            return 0;
        }
    }
    printf("%d\n", n == m ? 0 : common + 1);
}
