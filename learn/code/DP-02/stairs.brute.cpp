// Brute force: the direct double loop, k additions per step.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k, b;
    cin >> n >> k >> b;
    vector<int> broken(n + 1, 0);
    while (b--) {
        int x;
        cin >> x;
        broken[x] = 1;
    }
    vector<long long> w(n + 1, 0);
    w[0] = 1;
    for (int i = 1; i <= n; ++i)
        if (!broken[i])
            for (int j = max(0, i - k); j < i; ++j) w[i] = (w[i] + w[j]) % 998244353;
    cout << w[n] << "\n";
}
