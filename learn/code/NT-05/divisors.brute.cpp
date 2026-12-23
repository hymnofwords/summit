#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    int top = *max_element(a.begin(), a.end());
    vector<long long> e(top + 1, 0);
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) e[gcd(a[i], a[j])]++;
    for (int g = 1; g <= top; ++g) cout << e[g] << " \n"[g == top];
}
