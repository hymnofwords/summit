#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long a, m;
        cin >> a >> m;
        long long r = a % m;
        long long q = a / m;
        long long fr = r < 0 ? r + m : r;
        long long fq = r < 0 ? q - 1 : q;
        cout << fq << " " << fr << " " << q << " " << r << "\n";
    }
    return 0;
}
