// Brute for "Any negative?": stores each test case, then checks its smallest value.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> v(n);
        for (int& x : v) cin >> x;
        cout << (*min_element(v.begin(), v.end()) < 0 ? "YES" : "NO") << "\n";
    }
}
