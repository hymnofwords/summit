#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    for (int i = 0; i < n; ++i)
        if (all_of(a.begin(), a.end(), [&](int x) { return x <= a[i]; })) { cout << a[i] << " " << i + 1 << "\n"; break; }
}
