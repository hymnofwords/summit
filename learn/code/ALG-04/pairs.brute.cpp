#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using cd = complex<double>;
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    for (int s = 0; s <= 40; ++s) {
        ll k = 0;
        for (int x : a)
            for (int y : b) k += x + y == s;
        cout << k << " ";
    }
    cout << "\n";
}
