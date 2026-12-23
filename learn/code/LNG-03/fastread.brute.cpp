#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    multiset<long long> s;
    for (int i = 0; i < n; i++) { long long x; cin >> x; s.insert(x); }
    cout << accumulate(s.begin(), s.end(), 0LL) << " " << *s.rbegin() << "\n";
}
