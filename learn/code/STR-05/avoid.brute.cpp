#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string p;
    int n, k;
    cin >> p >> n >> k;
    ll count = 0;
    string s(n, 'a');
    function<void(int)> go = [&](int i) {
        if (i == n) {
            count += s.find(p) == string::npos;
            return;
        }
        for (int c = 0; c < k; ++c) s[i] = char('a' + c), go(i + 1);
    };
    go(0);
    cout << count % 1000000007 << "\n";
}
