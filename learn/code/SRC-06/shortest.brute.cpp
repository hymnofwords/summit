#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; long long S;
    scanf("%d %lld", &n, &S);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    int best = -1;
    for (int l = 0; l < n; ++l) {
        long long sum = 0;
        for (int r = l; r < n; ++r) {
            sum += a[r];
            if (sum >= S) { if (best < 0 || r - l + 1 < best) best = r - l + 1; break; }
        }
    }
    printf("%d\n", best);
}
