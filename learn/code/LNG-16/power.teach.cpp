#include <bits/stdc++.h>
using namespace std;

long long powMod(long long a, long long e, long long m) {
    if (e == 0) return 1 % m;
    long long half = powMod(a, e / 2, m);
    long long res = half * half % m;
    if (e % 2 == 1) res = res * (a % m) % m;
    return res;
}

int main() {
    long long a, e, m;
    while (cin >> a >> e >> m) cout << powMod(a, e, m) << "\n";
}
