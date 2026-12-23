#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    u64 p;
    cin >> p;
    for (u64 g = 1; g < p; ++g) {
        set<u64> seen;
        u64 x = 1;
        for (u64 i = 0; i + 1 < p; ++i) x = x * g % p, seen.insert(x);
        if (seen.size() == p - 1) { cout << g << "\n"; break; }
    }
}
