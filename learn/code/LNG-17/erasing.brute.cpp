#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n), b;
    for (int& x : a) cin >> x;
    for (int x : a) if (x % k != 0) b.push_back(x);
    if (b.empty()) { cout << "empty\n"; return 0; }
    for (size_t i = 0; i < b.size(); ++i) cout << b[i] << (i + 1 < b.size() ? " " : "\n");
}
