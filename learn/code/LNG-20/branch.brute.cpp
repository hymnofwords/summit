#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long t;
    cin >> n >> t;
    long long s = 0, x;
    for (int i = 0; i < n; ++i) { cin >> x; if (x >= t) s += x; }
    cout << s << "\n";
}
