#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, e, m;
    while (cin >> a >> e >> m) {
        long long r = 1 % m, x = a % m;
        for (; e > 0; e >>= 1) {
            if (e & 1) r = r * x % m;
            x = x * x % m;
        }
        cout << r << "\n";
    }
}
