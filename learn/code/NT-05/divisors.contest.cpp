#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// exact[g] = number of index pairs i < j with gcd(a[i], a[j]) = g
vector<long long> pairsByGcd(const vector<int>& a) {
    int top = *max_element(a.begin(), a.end());
    vector<long long> freq(top + 1, 0), exact(top + 1, 0);
    for (int x : a) freq[x]++;
    for (int d = top; d >= 1; --d) {
        long long c = 0;
        for (int x = d; x <= top; x += d) c += freq[x];     // elements divisible by d
        exact[d] = c * (c - 1) / 2;                         // pairs whose gcd is a multiple of d
        for (int x = 2 * d; x <= top; x += d) exact[d] -= exact[x];
    }
    return exact;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    auto e = pairsByGcd(a);
    for (size_t g = 1; g < e.size(); ++g) cout << e[g] << " \n"[g + 1 == e.size()];
}
