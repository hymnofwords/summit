#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<long long> h(n);
    for (auto& x : h) cin >> x;
    cout << max_element(h.begin(), h.end()) - h.begin() + 1 << "\n";
}
