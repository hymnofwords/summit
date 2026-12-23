#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int k = R(1, 4), x = R(0, 5000);
    cout << k << "\n";
    for (int i = 0; i < k; ++i) {
        int n = R(1, 30), s = R(0, 3) ? x % n : R(0, n - 1);
        cout << s << " " << n << "\n";
    }
}
