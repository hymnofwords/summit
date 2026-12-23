#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int m = R(1, 5);
    cout << m << "\n";
    while (m--) {
        int a = R(-5, 5), b = R(-5, 5), c, d;
        do c = R(-5, 5), d = R(-5, 5); while (c == a && d == b);
        cout << a << " " << b << " " << c << " " << d << "\n";
    }
}
