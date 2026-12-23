#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    a.erase(remove_if(a.begin(), a.end(), [&](int x) { return x % k == 0; }), a.end());
    if (a.empty()) { cout << "empty\n"; return 0; }
    for (size_t i = 0; i < a.size(); ++i) cout << a[i] << (i + 1 < a.size() ? " " : "\n");
}
