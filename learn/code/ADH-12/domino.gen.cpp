#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(2, 6), m = R(2, 6);
    int a = R(0, n * m - 1), b = R(0, n * m - 2);
    if (b >= a) ++b;
    cout << n << " " << m << " " << a / m << " " << a % m << " " << b / m << " " << b % m << "\n";
}
