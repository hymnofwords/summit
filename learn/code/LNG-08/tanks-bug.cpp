// LNG-08.04 Story bug: updates left-to-right in place, so tank 1 forwards water it just received!
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    int n, rounds;
    cin >> n >> rounds;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int r = 0; r < rounds; r++) {
        for (int i = 0; i + 1 < n; i++) {
            long long send = a[i] / 2;     // a[i] already grew from i - 1!
            a[i] -= send;
            a[i + 1] += send;
        }
    }
    for (int i = 0; i < n; i++) cout << (i ? " " : "") << a[i];
    cout << "\n";
    // [endregion]
}
