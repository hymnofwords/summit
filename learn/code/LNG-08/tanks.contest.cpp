// LNG-08.04 Example 1 (contest): sweep right-to-left so each read sees an untouched left neighbour!
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region tanks]
    int n, rounds;
    cin >> n >> rounds;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int r = 0; r < rounds; r++) {
        for (int i = n - 2; i >= 0; i--) { // reverse order protects a[i]
            long long send = a[i] / 2;
            a[i] -= send;
            a[i + 1] += send;
        }
    }
    for (int i = 0; i < n; i++) cout << (i ? " " : "") << a[i];
    cout << "\n";
    // [endregion]
}
