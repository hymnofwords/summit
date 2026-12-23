#include <bits/stdc++.h>
using namespace std;

void rotateThree(int& a, int& b, int& c) {
    int last = c;
    c = b;
    b = a;
    a = last;
}

int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    while (q--) {
        int i, j, k;
        cin >> i >> j >> k;
        rotateThree(a[i], a[j], a[k]);
    }
    for (int i = 0; i < n; ++i) cout << a[i] << " \n"[i + 1 == n];
}
