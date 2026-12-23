#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    // [region idioms]
    int n = 5;
    vector<ll> a(n);                    // n zeros; then fill with: for (auto& x : a) cin >> x;
    vector<int> b(n, -1);               // n copies of -1
    vector<int> c = {4, 1, 3};          // from a list
    vector<int> d;                      // empty; grows with push_back
    d.reserve(n);                       // optional: room for n, size still 0
    for (int i = 0; i < n; i++) d.push_back(i * i);
    int last = d.back();                // last element (the vector must not be empty)
    d.pop_back();                       // remove it
    a.assign(3, 7);                     // a becomes {7, 7, 7}
    b.resize(8);                        // grows to 8; the 3 new elements are 0
    c.clear();                          // size 0 (the capacity is kept)
    for (const auto& x : d) cout << x << ' ';   // read-only loop, no copies
    cout << '\n';
    int m = (int)d.size();              // convert once: size() is unsigned
    for (int i = m - 1; i >= 0; i--) cout << d[i] << ' ';
    cout << '\n' << last << ' ' << a.size() << ' ' << b.size() << ' ' << c.empty() << '\n';
    // [endregion]
}
