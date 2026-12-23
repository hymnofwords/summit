#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 12), x = 0;
    cout << n << " " << R(0, 60) << "\n";
    for (int i = 0; i < n; ++i) x += R(1, 9), cout << x << " ";
    cout << "\n";
}
