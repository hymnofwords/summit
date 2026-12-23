#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int q = R(1, 30);
    cout << q << "\n";
    int span = R(0, 1) ? 8 : 1000000;
    while (q--) {
        if (R(0, 1)) cout << "1 " << R(-9, 9) << " " << R(-50, 50) << "\n";
        else cout << "2 " << R(-span, span) << "\n";
    }
}
