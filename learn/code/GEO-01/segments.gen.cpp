#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    for (int i = 0; i < 8; ++i) cout << R(-3, 3) << " ";
    cout << "\n";
}
