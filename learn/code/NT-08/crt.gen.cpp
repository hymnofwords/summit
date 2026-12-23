#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int k = R(1, 4);
    cout << k << "\n";
    while (k--) {
        int m = R(1, 12);
        cout << R(0, m - 1) << " " << m << "\n";
    }
}
