#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int q = R(1, 8);
    cout << q << "\n";
    while (q--) {
        int l = R(0, 200), r = R(l, 200);
        cout << l << " " << r << " " << R(0, R(0, 1) ? 6 : 200) << "\n";
    }
}
