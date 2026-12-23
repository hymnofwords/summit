#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n), d(n);
    for (auto& x : a) cin >> x;
    ranges::sort(a);
    adjacent_difference(a.begin(), a.end(), d.begin());
    cout << *min_element(d.begin() + 1, d.end()) << "\n";
}
