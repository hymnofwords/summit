#include <bits/stdc++.h>
using namespace std;
// Tries every whole price from 1 to the largest value and counts the buyers by scanning.
int main() {
    int n;
    cin >> n;
    vector<long long> v(n);
    for (auto& x : v) cin >> x;
    long long top = *max_element(v.begin(), v.end());
    long long bestMoney = 0, bestPrice = 0;
    for (long long p = 1; p <= top; ++p) {
        long long buyers = 0;
        for (long long x : v) if (x >= p) ++buyers;
        if (p * buyers > bestMoney) { bestMoney = p * buyers; bestPrice = p; }
    }
    cout << bestMoney << " " << bestPrice << "\n";
}
