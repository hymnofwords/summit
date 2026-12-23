#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
// [region snippet]
// smallest cyclic string over k digits containing every word of length n exactly once
string deBruijn(int k, int n) {
    vector<int> a(n + 1, 0);
    string out;
    function<void(int, int)> gen = [&](int t, int p) {      // a[1..t-1] built, p = its Lyndon period
        if (t > n) {
            if (n % p == 0)
                for (int i = 1; i <= p; ++i) out += (char)('0' + a[i]);   // one Lyndon word
            return;
        }
        a[t] = a[t - p];
        gen(t + 1, p);
        for (int c = a[t - p] + 1; c < k; ++c) a[t] = c, gen(t + 1, t);
    };
    gen(1, 1);
    return out;
}
// [endregion]
int main() {
    int k, n;
    cin >> k >> n;
    cout << deBruijn(k, n) << "\n";
}
