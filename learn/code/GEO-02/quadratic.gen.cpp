#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int a = 0;
    while (!a) a = R(-5, 5);
    if (R(0, 1)) cout << a << " " << R(-10, 10) << " " << R(-10, 10) << "\n";
    else {
        int p = R(-20, 20), q = R(-20, 20);
        cout << a << " " << -a * (p + q) << " " << a * p * q << "\n";
    }
}
