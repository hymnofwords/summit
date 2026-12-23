#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using cd = complex<double>;
int main() {
    string t, p;
    cin >> t >> p;
    vector<int> r;
    for (size_t s = 0; s + p.size() <= t.size(); ++s) {
        bool ok = true;
        for (size_t i = 0; i < p.size(); ++i) ok &= p[i] == '?' || t[s + i] == '?' || p[i] == t[s + i];
        if (ok) r.push_back(s);
    }
    cout << r.size() << "\n";
    for (int x : r) cout << x << " ";
    cout << "\n";
}
