#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// board n x m (both at least 2) with two different cells removed: can dominoes cover the rest?
bool tileable(int n, int m, int r1, int c1, int r2, int c2) {
    if ((n * m) % 2 != 0) return false;                 // an odd number of squares is left
    return (r1 + c1) % 2 != (r2 + c2) % 2;              // the two holes must have different colours
}
// [endregion]
int main() {
    int n, m, r1, c1, r2, c2;
    cin >> n >> m >> r1 >> c1 >> r2 >> c2;
    cout << (tileable(n, m, r1, c1, r2, c2) ? "YES" : "NO") << "\n";
}
