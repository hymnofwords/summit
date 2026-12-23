#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 7), k = R(1, 8);
    cout << n << "\n";
    while (n--) {
        int a = R(-k, k), b = R(-k, k), c = R(-k, k), d = R(-k, k);
        cout << min(a, c) << " " << min(b, d) << " " << max(a, c) << " " << max(b, d) << "\n";
    }
}
