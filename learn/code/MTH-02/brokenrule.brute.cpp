#include <bits/stdc++.h>
using namespace std;

int main() {
    long long k;
    int n;
    cin >> k >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    int answer = 0;
    for (int i = 0; i + 1 < n && answer == 0; ++i) {
        // look the pair up in the truth table of P implies Q: only the row (true, false) is "no"
        int P = (a[i] % k == 0), Q = (a[i + 1] > a[i]);
        static const int table[2][2] = {{1, 1}, {0, 1}};
        if (!table[P][Q]) answer = i + 1;
    }
    cout << answer << "\n";
}
