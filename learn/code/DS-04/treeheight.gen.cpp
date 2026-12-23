#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9391 + 97);
    int n = 1 + rng() % 12, mode = rng() % 4;
    vector<int> a(n);
    iota(a.begin(), a.end(), 1);
    if (mode == 1) reverse(a.begin(), a.end());
    if (mode >= 2) shuffle(a.begin(), a.end(), rng);
    if (mode == 3) for (int& x : a) x = x * 1000003 - 500000000;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d%c", a[i], i + 1 == n ? '\n' : ' ');
}
