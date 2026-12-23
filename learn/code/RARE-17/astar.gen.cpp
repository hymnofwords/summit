#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int rows = R(1, 6), cols = R(1, 6), walls = R(0, 35);
    cout << rows << " " << cols << "\n";
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            bool corner = (!r && !c) || (r == rows - 1 && c == cols - 1);
            cout << (!corner && R(1, 100) <= walls ? '#' : (char)('0' + R(1, 9)));
        }
        cout << "\n";
    }
}
