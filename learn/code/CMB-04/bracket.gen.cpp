#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int len = R(0, 16), n = R(0, len);
    string p;
    for (int i = 0; i < n; ++i) p += R(0, 2) ? '(' : ')';
    cout << len << " " << (p.empty() ? "-" : p) << "\n";
}
