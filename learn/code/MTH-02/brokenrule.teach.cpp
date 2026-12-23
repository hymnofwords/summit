#include <bits/stdc++.h>
using namespace std;

int main() {
    long long k;
    int n;
    cin >> k >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    // The rule is "if a[i] is a multiple of k then a[i+1] > a[i]". It is broken only when the
    // condition holds and the conclusion fails. Every other pair keeps the promise.
    for (int i = 0; i + 1 < n; ++i) {
        bool condition = a[i] % k == 0;
        bool conclusion = a[i + 1] > a[i];
        if (condition && !conclusion) {
            cout << i + 1 << "\n";
            return 0;
        }
    }
    cout << 0 << "\n";
}
