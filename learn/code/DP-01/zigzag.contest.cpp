// Longest zigzag subsequence, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    // [region snippet]
    int up = 1, down = 1;
    for (int i = 1; i < n; ++i) {
        if (a[i] > a[i - 1]) up = down + 1;
        else if (a[i] < a[i - 1]) down = up + 1;
    }
    // [endregion]
    printf("%d\n", max(up, down));
}
