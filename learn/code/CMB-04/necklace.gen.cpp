#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 9), k = R(1, 4);
    cout << n << " " << (n > 7 ? min(k, 3) : k) << "\n";
}
