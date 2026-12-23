#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// a plain loop with no dependency between steps: the compiler may do several at once
long long countMatches(const vector<int>& a, const vector<int>& b) {
    long long same = 0;
    for (size_t i = 0; i < a.size(); ++i) same += a[i] == b[i];
    return same;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    cout << countMatches(a, b) << "\n";
}
