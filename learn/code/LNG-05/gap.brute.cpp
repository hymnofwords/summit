// LNG-05.08 Check: reads everything first, then adds the negative number.
#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<long long> v;
    for (long long x; cin >> x;) v.push_back(x);
    for (size_t i = 1; i + 1 < v.size(); i += 2) cout << v[i] + -v[i + 1] << "\n";
}
