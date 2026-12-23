#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// split 1..n into two groups of equal total: size of the smallest group that works, or -1
ll smallestGroup(ll n) {
    ll total = n * (n + 1) / 2;
    if (total % 2 != 0) return -1;                    // an odd total cannot be halved
    ll half = total / 2, sum = 0, k = 0;
    while (sum < half) sum += n - k, ++k;             // take the largest numbers until half is covered
    return k;                                         // every value in between is reachable with k numbers
}
// [endregion]
int main() {
    ll n;
    cin >> n;
    cout << smallestGroup(n) << "\n";
}
