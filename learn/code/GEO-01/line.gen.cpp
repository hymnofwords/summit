#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int x1 = R(-8, 8), y1 = R(-8, 8), x2 = R(-8, 8), y2 = R(-8, 8);
    if (x1 == x2 && y1 == y2) ++x2;
    cout << x1 << " " << y1 << " " << x2 << " " << y2 << "\n";
}
