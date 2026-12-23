#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int q;
    cin >> q;
    while (q--) {
        long long n, m, a, b, s = 0;
        cin >> n >> m >> a >> b;
        for (long long i = 0; i < n; ++i) s += (a * i + b) / m;
        cout << s << "\n";
    }
}
