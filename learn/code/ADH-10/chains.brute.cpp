#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<int> chain(n + 1, 1);
    int best = 1;
    for (int x = 1; x <= n; ++x) {           // longest divisor chain: its members need different groups
        for (int d = 1; d < x; ++d)
            if (x % d == 0) chain[x] = max(chain[x], chain[d] + 1);
        best = max(best, chain[x]);
    }
    cout << best << "\n";
}
