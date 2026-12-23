#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 10);
    cout << n << " " << R(0, 60) << "\n";
    while (n--) cout << R(0, 20) << " " << R(0, 30) << "\n";
}
