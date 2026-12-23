#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 8);
    cout << n << "\n";
    while (n--) {
        int a = R(0, 10), b = R(0, 10);
        cout << a << " " << b << " " << a + R(0, 7) << " " << b + R(0, 7) << "\n";
    }
}
