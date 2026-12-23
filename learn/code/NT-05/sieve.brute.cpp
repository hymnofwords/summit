#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        int phi = 0, d = 0, mu = 1, x = i;
        for (int j = 1; j <= i; ++j) { phi += gcd(i, j) == 1; d += i % j == 0; }
        for (int p = 2; p <= x; ++p)
            if (x % p == 0) {
                int e = 0;
                while (x % p == 0) x /= p, ++e;
                mu = e > 1 ? 0 : -mu;
            }
        cout << phi << " " << mu << " " << d << "\n";
    }
}
