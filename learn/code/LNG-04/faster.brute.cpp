// LNG-04.06 Check: compare the two divisions digit by digit, like long division on paper.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        long long a, b, c, d; cin >> a >> b >> c >> d;
        int result = 0;
        for (int i = 0; i < 25 && !result; i++) {
            if (a / b != c / d) result = a / b > c / d ? 1 : 2;
            a = a % b * 10; c = c % d * 10;
        }
        cout << (result == 0 ? "SAME" : result == 1 ? "FIRST" : "SECOND") << "\n";
    }
}
