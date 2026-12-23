#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
// exponent of the prime p in C(n, k): the number of carries when adding k and n - k in base p
int carries(ll n, ll k, ll p) {
    ll a = k, b = n - k;
    int carry = 0, count = 0;
    while (a || b || carry) {
        carry = (a % p + b % p + carry) >= p;
        count += carry;
        a /= p, b /= p;
    }
    return count;
}
// [endregion]
int main() {
    ll n, k, p;
    cin >> n >> k >> p;
    cout << carries(n, k, p) << "\n";
}
