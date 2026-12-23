#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 3000), k = R(0, 6);
    cout << n << " " << k << "\n";
    for (int i = 0; i < k; ++i) cout << R(1, 40) << " ";
    cout << "\n";
}
