#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    map<int, int> cnt;
    for (int x; cin >> x;) ++cnt[x];
    for (auto [v, c] : cnt) cout << v << " " << c << "\n";
}
