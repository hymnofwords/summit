// Input: a b d n. Output: T(n), where T(n) = n^d for n < b and T(n) = a*T(floor(n/b)) + n^d otherwise.
#include <bits/stdc++.h>
using namespace std;
// [region solve]
long long T(long long a, long long b, int d, long long n) {
    long long own = d == 0 ? 1 : d == 1 ? n : n * n;       // work done by this call itself
    if (n < b) return own;
    return a * T(a, b, d, n / b) + own;                     // a identical children
}
// [endregion]
int main() {
    long long a, b, n; int d;
    cin >> a >> b >> d >> n;
    cout << T(a, b, d, n) << "\n";
}
