#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    set<vector<int>, greater<vector<int>>> p;
    for (int mask = 0; mask < 1 << (n - 1); ++mask) {
        vector<int> v;
        int len = 1;
        for (int i = 0; i < n - 1; ++i)
            if (mask >> i & 1) v.push_back(len), len = 1;
            else ++len;
        v.push_back(len);
        sort(v.rbegin(), v.rend());
        p.insert(v);
    }
    set<vector<int>> q;
    long long total = 1;
    for (int i = 0; i < m; ++i) total *= m;
    for (long long c = 0; c < total; ++c) {
        vector<int> v(m), name(m, -1);
        long long x = c;
        int next = 0;
        for (int i = 0; i < m; ++i) {
            int lab = x % m;
            x /= m;
            if (name[lab] < 0) name[lab] = next++;
            v[i] = name[lab];
        }
        q.insert(v);
    }
    cout << p.size() << "\n";
    for (auto& v : p) {
        for (int x : v) cout << x << " ";
        cout << "\n";
    }
    cout << q.size() << "\n";
    for (auto& v : q) {
        for (int x : v) cout << x << " ";
        cout << "\n";
    }
}
