#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// let this one function use wider instructions; the machine that runs it must have AVX2
__attribute__((target("avx2"), optimize("O3")))
long long dot(const vector<int>& a, const vector<int>& b) {
    long long s = 0;
    for (size_t i = 0; i < a.size(); ++i) s += static_cast<long long>(a[i]) * b[i];
    return s;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    cout << dot(a, b) << "\n";
}
