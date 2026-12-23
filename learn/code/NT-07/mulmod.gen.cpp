#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main(int, char** argv) {
    mt19937_64 rng(atoi(argv[1]));
    u64 m = rng() % 2 ? rng() >> 1 : rng() % 1000;
    cout << rng() << " " << rng() << " " << m + 1 << "\n";
}
