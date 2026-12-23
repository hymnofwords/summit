#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int N = R(1, 12), y = R(2, 9);
    cout << R(0, N) << " " << N << " " << R(1, y - 1) << " " << y << "\n";
}
