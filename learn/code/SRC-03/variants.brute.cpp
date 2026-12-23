// Reference: linear scans.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        string mode; int n; cin >> mode >> n;
        if (mode == "prefix") {
            string p; cin >> p; vector<string> w(n); for (auto& s : w) cin >> s;
            int first = n, count = 0;
            for (int i = n - 1; i >= 0; i--) if (w[i] >= p) first = i;
            for (auto& s : w) if (s.size() >= p.size() && s.substr(0, p.size()) == p) count++;
            cout << count << ' ' << first << '\n';
            continue;
        }
        long long x = 0; if (mode == "gallop") cin >> x;
        vector<long long> a(n); for (auto& v : a) cin >> v;
        if (mode == "peak") cout << max_element(a.begin(), a.end()) - a.begin() << '\n';
        else if (mode == "rotmin") cout << min_element(a.begin(), a.end()) - a.begin() << '\n';
        else { int i = 0; while (i < n && a[i] < x) i++; cout << i << '\n'; }
    }
}
