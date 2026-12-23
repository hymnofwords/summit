#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main() {
    string t, p;
    cin >> t >> p;
    vector<int> v;
    for (int s = 0; s + p.size() <= t.size(); ++s) {
        bool ok = true;
        for (int j = 0; j < (int)p.size(); ++j) ok &= p[j] == '?' || t[s + j] == '?' || p[j] == t[s + j];
        if (ok) v.push_back(s);
    }
    cout << v.size() << "\n";
    for (int x : v) cout << x << " ";
    cout << "\n";
}
