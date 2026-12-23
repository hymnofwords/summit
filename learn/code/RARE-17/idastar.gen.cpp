#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    vector<int> b{1, 2, 3, 4, 5, 6, 7, 8, 0};
    int z = 8;
    for (int k = R(0, 24); k > 0;) {
        int step = (R(0, 1) ? 1 : 3) * (R(0, 1) ? 1 : -1), at = z + step;
        if (at < 0 || at > 8 || (abs(step) == 1 && at / 3 != z / 3)) continue;
        swap(b[z], b[at]);
        z = at;
        --k;
    }
    if (R(1, 100) <= 3) {                       // a few impossible boards
        int i = z == 0 ? 1 : 0, j = z == 2 || i == 2 ? 3 : 2;
        swap(b[i], b[j]);
    }
    for (int x : b) cout << x << " ";
    cout << "\n";
}
