#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int h = R(1, 4), w = R(1, 4);
    cout << h << " " << w << "\n";
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) cout << (R(0, 7) ? '.' : '#');
        cout << "\n";
    }
}
