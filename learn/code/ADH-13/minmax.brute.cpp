#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& v : a) cin >> v;
    cout << min_element(a.begin(), a.end()) - a.begin() + 1 << " " << max_element(a.begin(), a.end()) - a.begin() + 1
         << " " << (n == 1 ? 0 : (3 * n + 1) / 2 - 2) << "\n";
}
