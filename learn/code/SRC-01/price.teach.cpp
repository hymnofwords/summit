#include <bits/stdc++.h>
using namespace std;

// Customer i buys one ticket if the price is at most v[i]. Choose the price that gives the most money.
// Fix the price: the best price is always one of the values v[i], so try each of them.
int main() {
    int n;
    cin >> n;
    vector<long long> v(n);
    for (auto& x : v) cin >> x;
    sort(v.begin(), v.end());                              // sorted, the buyers at price v[i] are v[i..n-1]
    long long bestMoney = 0, bestPrice = 0;
    for (int i = 0; i < n; ++i) {
        if (i > 0 && v[i - 1] == v[i]) continue;           // equal values: the first copy already counts every buyer
        long long price = v[i];
        long long buyers = n - i;                          // everyone from position i on can pay v[i]
        long long money = price * buyers;                  // up to 10^9 * 2 * 10^5: 64 bits
        if (money > bestMoney) {                           // prices go up, so the first best is the smallest
            bestMoney = money;
            bestPrice = price;
        }
    }
    cout << bestMoney << " " << bestPrice << "\n";
}
