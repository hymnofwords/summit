#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
// sum over i in [0, n) of floor((a i + b) / m), with a, b >= 0 and m > 0
u64 floorSum(u64 n, u64 m, u64 a, u64 b) {
    u64 total = 0;
    while (n) {
        if (a >= m) total += n * (n - 1) / 2 * (a / m), a %= m;
        if (b >= m) total += n * (b / m), b %= m;
        u64 top = a * n + b;                                    // largest numerator just past the end
        if (top < m) break;
        n = top / m, b = top % m;                               // swap the roles of the two axes
        swap(m, a);
    }
    return total;
}
// [endregion]
int main() {
    u64 n, m, a, b;
    cin >> n >> m >> a >> b;
    cout << floorSum(n, m, a, b) << "\n";
}
