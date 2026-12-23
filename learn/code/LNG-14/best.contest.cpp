#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    auto it = max_element(a.begin(), a.end());
    cout << *it << " " << it - a.begin() + 1 << "\n";
}
