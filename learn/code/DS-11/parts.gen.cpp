#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int k = R(1, 30), top = R(1, 12);
    cout << k << "\n";
    for (int i = 0; i < k; ++i) cout << R(1, top) << " ";
    cout << "\n";
}
