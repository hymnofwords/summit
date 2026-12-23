#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 10), k = R(1, 4);
    cout << n << "\n";
    while (n--) {
        int x, y;
        do x = R(-k, k), y = R(-k, k); while (!x && !y);
        cout << x << " " << y << "\n";
    }
}
