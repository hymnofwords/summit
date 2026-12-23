#include <iostream>
using namespace std;

// [region fixed]
void solve() {
    int n;
    cin >> n;
    long long sum = 0;  // local — fresh 0 on every call!
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        sum += x;
    }
    cout << sum << '\n';
}
// [endregion]

int main() {
    int t;
    cin >> t;
    while (t--) solve();
}
