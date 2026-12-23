#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    for (int i = 0; i < n; ++i) {
        int p = 0;
        for (int j = i + 1; j < n && !p; ++j) if (a[j] > a[i]) p = j + 1;
        cout << p << " ";
    }
    cout << "\n";
}
