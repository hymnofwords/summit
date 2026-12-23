#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> v(n); for (auto& x : v) cin >> x;
    sort(v.begin(), v.end());
    cout << v.back() << " " << v.front() << " " << v.back() - v.front() << "\n";
}
