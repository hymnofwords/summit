#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(2, 40), k = R(1, 30);
    int big = R(0, 4) == 0 ? 30000000 : 1;
    cout << n << "\n";
    while (n--) cout << R(-k, k) * big << " " << R(-k, k) * big << "\n";
}
