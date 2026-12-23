#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    u64 a, p;
    cin >> a >> p;
    long long found = -1;
    for (u64 x = 0; x < p; ++x)
        if (x * x % p == a % p) { found = x; break; }
    cout << found << "\n";
}
