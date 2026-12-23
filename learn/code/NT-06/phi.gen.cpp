#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int q = R(1, 6);
    cout << q << "\n";
    while (q--) cout << R(1, 200) << " ";
    cout << "\n";
}
