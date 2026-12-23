#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    long long total = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) total += gcd(i, j) == 1;
    cout << total << "\n";
}
