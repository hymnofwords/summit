// Matching DNA, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    string a, b;
    cin >> a >> b;
    // [region snippet]
    int n = a.size(), m = b.size();
    vector<int> prev(m + 1), cur(m + 1);
    for (int j = 0; j <= m; ++j) prev[j] = -2 * j;
    for (int i = 1; i <= n; ++i) {
        cur[0] = -2 * i;
        for (int j = 1; j <= m; ++j) cur[j] = max({prev[j - 1] + (a[i - 1] == b[j - 1] ? 2 : -1), prev[j] - 2, cur[j - 1] - 2});
        swap(prev, cur);
    }
    // [endregion]
    printf("%d\n", prev[m]);
}
