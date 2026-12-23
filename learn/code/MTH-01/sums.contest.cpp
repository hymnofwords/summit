#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll n, k;
    if (!(cin >> n >> k)) return 0;
    ll c = n / k;
    ll o = (n + 1) / 2;
    cout << n * (n + 1) / 2 << " " << n * (n + 1) * (2 * n + 1) / 6 << " " << o * o << " "
         << c << " " << k * c * (c + 1) / 2 << " " << (1LL << (n % 40 + 1)) - 1 << "\n";
    return 0;
}
