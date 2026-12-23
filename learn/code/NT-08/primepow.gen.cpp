#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int ps[] = {2, 3, 5, 7};
    int p = ps[R(0, 3)], e = R(1, p == 2 ? 6 : p == 3 ? 4 : 3), n = R(0, 400);
    cout << n << " " << R(0, n) << " " << p << " " << e << "\n";
}
