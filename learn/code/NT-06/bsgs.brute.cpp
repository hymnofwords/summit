#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int q;
    cin >> q;
    while (q--) {
        long long a, b, m, answer = -1;
        cin >> a >> b >> m;
        long long value = 1 % m;
        for (int x = 0; x <= 2 * m + 5; ++x) {
            if (value == b % m) {
                answer = x;
                break;
            }
            value = value * a % m;
        }
        cout << answer << "\n";
    }
}
