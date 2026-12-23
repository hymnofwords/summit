#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, e, m;
    while (cin >> a >> e >> m) {
        __int128 r = 1 % m;
        for (long long i = 0; i < e; ++i) r = r * a % m;
        cout << (long long)r << "\n";
    }
}
