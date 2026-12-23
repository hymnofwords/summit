// LNG-04.03 Example 2: can you pay for n tickets at price p with k coins? All numbers go up to 10^18.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region afford]
    int t;
    cin >> t;
    while (t--) {
        long long n, p, k;
        cin >> n >> p >> k;
        long long most = k / p;          // so many tickets can be paid
        cout << (n <= most ? "YES" : "NO") << "\n";
    }
    // [endregion]
}
