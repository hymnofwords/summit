#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// n x n matrices stored row after row; the inner loop walks memory in order
vector<long long> multiply(const vector<long long>& a, const vector<long long>& b, int n) {
    vector<long long> c(n * n, 0);
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k) {
            long long v = a[i * n + k];
            for (int j = 0; j < n; ++j) c[i * n + j] += v * b[k * n + j];
        }
    return c;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<long long> a(n * n), b(n * n);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    vector<long long> c = multiply(a, b, n);
    for (int i = 0; i < n * n; ++i) cout << c[i] << (i % n == n - 1 ? "\n" : " ");
}
