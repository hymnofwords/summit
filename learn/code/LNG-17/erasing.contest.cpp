#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    erase_if(a, [&](int x) { return x % k == 0; });
    if (a.empty()) return cout << "empty\n", 0;
    for (size_t i = 0; i < a.size(); ++i) cout << a[i] << " \n"[i + 1 == a.size()];
}
