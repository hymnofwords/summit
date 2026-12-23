#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, target;
    cin >> n >> target;
    vector<int> a(n), order(n);
    for (int& x : a) cin >> x;
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int i, int j) {
        long long di = abs((long long)a[i] - target), dj = abs((long long)a[j] - target);
        if (di != dj) return di < dj;
        return i < j;
    });
    for (int i : order) cout << i << " ";
    cout << "\n";
}
