#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    for (int v = -20; v <= 20; ++v) {
        auto c = count(a.begin(), a.end(), v);
        if (c) cout << v << " " << c << "\n";
    }
}
