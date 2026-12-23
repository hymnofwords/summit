#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int k = R(1, 4);
    cout << R(1, k > 2 ? 6 : 10) << " " << k << "\n";
}
