// Reference: try every pair.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; long long s; cin >> n >> s; vector<long long> a(n); for (auto& v : a) cin >> v;
    long long c = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (a[i] + a[j] <= s) c++;
    cout << c << '\n';
}
