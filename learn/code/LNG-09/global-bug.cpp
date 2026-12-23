// demo: stale global variable leaks across t test cases!
#include <iostream>
using namespace std;

// [region bug]
int sum = 0;  // global — NOT reset between test cases!

void solve() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x;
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
