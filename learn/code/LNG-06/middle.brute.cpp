// LNG-06.07 Check: sort the three and take the second.
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<long long> v(3);
    for (auto& x : v) cin >> x;
    sort(v.begin(), v.end());
    cout << v[1] << "\n";
}
