#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 1000000007;
// [region snippet]
// h[S] = sum of f[A] * g[B] over all pairs with A or B equal to S
vector<int> coverProduct(vector<int> f, vector<int> g) {
    int size = f.size();
    for (int bit = 1; bit < size; bit <<= 1)
        for (int s = 0; s < size; ++s)
            if (s & bit) f[s] = (f[s] + f[s ^ bit]) % MOD, g[s] = (g[s] + g[s ^ bit]) % MOD;
    for (int s = 0; s < size; ++s) f[s] = (ll)f[s] * g[s] % MOD;
    for (int bit = 1; bit < size; bit <<= 1)
        for (int s = 0; s < size; ++s)
            if (s & bit) f[s] = (f[s] - f[s ^ bit] + MOD) % MOD;
    return f;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> f(1 << n), g(1 << n);
    for (int& x : f) cin >> x;
    for (int& x : g) cin >> x;
    for (int x : coverProduct(f, g)) cout << x << " ";
    cout << "\n";
}
