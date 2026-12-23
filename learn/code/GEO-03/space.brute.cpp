#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ll p[4][4];
    for (auto& r : p) { cin >> r[0] >> r[1] >> r[2]; r[3] = 1; }
    int perm[4] = {0, 1, 2, 3};
    ll det = 0;
    do {
        ll t = 1;
        int inv = 0;
        for (int i = 0; i < 4; ++i) {
            t *= p[i][perm[i]];
            for (int j = i + 1; j < 4; ++j) inv += perm[i] > perm[j];
        }
        det += inv % 2 ? -t : t;
    } while (next_permutation(perm, perm + 4));
    cout << -det << "\n";
}
