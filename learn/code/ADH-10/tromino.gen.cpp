#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int k = R(1, 5);
    cout << k << " " << R(0, (1 << k) - 1) << " " << R(0, (1 << k) - 1) << "\n";
}
