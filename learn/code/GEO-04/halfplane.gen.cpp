#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(0, 8);
    cout << n << "\n";
    while (n--) {
        int a = R(-6, 6), b = R(-6, 6), c = R(-6, 6), d = R(-6, 6);
        if (a == c && b == d) c = a + 1;
        cout << a << " " << b << " " << c << " " << d << "\n";
    }
}
