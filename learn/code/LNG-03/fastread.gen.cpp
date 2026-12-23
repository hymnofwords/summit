#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = 1 + int(rng() % 12);
    long long big = rng() % 3 == 0 ? 2147483647LL : 100;
    cout << n << "\n";
    for (int i = 0; i < n; i++) {
        cout << (long long)(rng() % (unsigned long long)(2 * big + 1)) - big;
        cout << (rng() % 5 == 0 ? "\n" : rng() % 5 == 0 ? "   " : " ");
    }
}
