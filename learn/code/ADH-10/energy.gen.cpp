#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 6);
    cout << n << "\n";
    while (n--) {
        int need = R(0, 12), d = R(-12, 12);
        if (-d > need) need = -d;
        cout << need << " " << d << "\n";
    }
}
