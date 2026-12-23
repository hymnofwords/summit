#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// a basis of the XOR span: how many distinct subset XORs, and the largest one
struct Basis {
    array<ll, 62> at{};
    int rank = 0;
    void add(ll x) {
        for (int bit = 61; bit >= 0; --bit) {
            if (!(x >> bit & 1)) continue;
            if (!at[bit]) {
                at[bit] = x, ++rank;                  // new independent direction
                return;
            }
            x ^= at[bit];                             // strip the leading bit and go on
        }
    }
    ll best() const {
        ll r = 0;
        for (int bit = 61; bit >= 0; --bit) r = max(r, r ^ at[bit]);
        return r;
    }
};
// [endregion]
int main() {
    int n;
    cin >> n;
    Basis b;
    while (n--) {
        ll x;
        cin >> x;
        b.add(x);
    }
    cout << (1LL << b.rank) << " " << b.best() << "\n";
}
