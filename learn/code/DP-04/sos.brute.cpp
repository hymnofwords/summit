#include <bits/stdc++.h>
using namespace std;
int main() {
    int k;
    cin >> k;
    vector<long long> a(1 << k);
    for (auto& v : a) cin >> v;
    vector<long long> out(1 << k, 0);
    for (int m = 0; m < (1 << k); ++m)
        for (int s = 0; s < (1 << k); ++s)
            if ((s & m) == s) out[m] += a[s];
    a = out;
    for (size_t i = 0; i < a.size(); ++i) cout << a[i] << " \n"[i + 1 == a.size()];
}
