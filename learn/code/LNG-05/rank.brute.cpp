// LNG-05.06 Check: sorts all times and looks for the first equal one.
#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<long long> v(4);
    for (auto& x : v) cin >> x;
    long long mine = v[0];
    sort(v.begin(), v.end());
    cout << find(v.begin(), v.end(), mine) - v.begin() + 1 << "\n";
}
