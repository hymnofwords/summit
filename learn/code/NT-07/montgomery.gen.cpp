#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main(int, char** argv) {
    mt19937_64 rng(atoi(argv[1]));
    int n = rng() % 8 + 1;
    u64 m = (rng() % 2 ? rng() % 1000 : rng() >> 2) | 1;
    cout << n << " " << m << "\n";
    while (n--) cout << (rng() % 3 ? rng() : rng() % 10) << " ";
    cout << "\n";
}
