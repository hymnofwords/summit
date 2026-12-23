// LNG-08.04 Example 1 (brute): computes send[i] array first, then applies all sends.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, rounds; cin >> n >> rounds;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    while (rounds--) {
        vector<long long> send(n, 0);
        for (int i = 0; i + 1 < n; i++) send[i] = a[i] / 2;
        for (int i = 0; i + 1 < n; i++) { a[i] -= send[i]; a[i + 1] += send[i]; }
    }
    for (int i = 0; i < n; i++) cout << (i ? " " : "") << a[i];
    cout << "\n";
}
