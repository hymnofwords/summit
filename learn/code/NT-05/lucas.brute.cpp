#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n, k, p;
    cin >> n >> k >> p;
    vector<long long> row(n + 1, 0);
    row[0] = 1;
    for (int i = 1; i <= n; ++i)
        for (int j = i; j > 0; --j) row[j] = (row[j] + row[j - 1]) % p;
    cout << (k <= n ? row[k] : 0) << "\n";
}
