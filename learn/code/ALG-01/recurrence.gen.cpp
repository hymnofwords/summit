#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int d = R(1, 5);
    cout << d << " " << R(0, 300) << "\n";
    for (int i = 0; i < 2 * d; ++i) cout << R(0, 9) << " ";
    cout << "\n";
}
