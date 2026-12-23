#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// z[i] = length of the common prefix of s and the suffix starting at i (the job of atcoder::z_algorithm)
vector<int> zArray(const vector<int>& s) {
    int n = s.size();
    vector<int> z(n, 0);
    if (n) z[0] = n;
    for (int i = 1, left = 0; i < n; ++i) {
        if (i < left + z[left]) z[i] = min(left + z[left] - i, z[i - left]);   // copy from the window
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];                 // extend by comparing
        if (i + z[i] > left + z[left]) left = i;
    }
    return z;
}
// suffix array of a sequence of integers (the job of the vector<int> form of atcoder::suffix_array)
vector<int> suffixArray(const vector<int>& s) {
    int n = s.size();
    vector<int> sa(n), rk = s, tmp(n);
    iota(sa.begin(), sa.end(), 0);
    for (int k = 1;; k *= 2) {
        auto key = [&](int i) { return pair(rk[i], i + k < n ? rk[i + k] : INT_MIN); };
        sort(sa.begin(), sa.end(), [&](int a, int b) { return key(a) < key(b); });
        if (n) tmp[sa[0]] = 0;
        for (int i = 1; i < n; ++i) tmp[sa[i]] = tmp[sa[i - 1]] + (key(sa[i - 1]) < key(sa[i]));
        rk = tmp;
        if (n == 0 || rk[sa[n - 1]] == n - 1) break;
    }
    return sa;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    for (int z : zArray(a)) cout << z << " ";
    cout << "\n";
    for (int i : suffixArray(a)) cout << i << " ";
    cout << "\n";
}
