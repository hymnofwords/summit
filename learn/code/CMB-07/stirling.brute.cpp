#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, k;
    cin >> n >> k;
    ll exact = 0, all = 0;
    vector<int> block(n, 0);
    function<void(int, int)> go = [&](int i, int used) {
        if (i == n) { ++all; exact += used == k; return; }
        for (int b = 0; b <= used; ++b) go(i + 1, max(used, b + 1));
    };
    go(0, 0);
    cout << exact << " " << all << "\n";
}
