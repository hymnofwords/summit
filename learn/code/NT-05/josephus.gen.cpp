#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 200), k = R(0, 3) ? R(1, 8) : R(1, 300);
    cout << n << " " << k << "\n";
}
