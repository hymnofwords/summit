#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    ll k;
    cin >> n >> k;
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    do {
        ll inv = 0;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) inv += p[i] > p[j];
        if (inv == k) {
            for (int v : p) cout << v << " ";
            cout << "\n";
            return 0;
        }
    } while (next_permutation(p.begin(), p.end()));
    cout << -1 << "\n";
}
