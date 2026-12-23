#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = rng() % 8;
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << (int)(rng() % 201) - 100 << (i + 1 < n ? ' ' : '\n');
    if (n == 0) cout << "\n";
    int q = 1 + rng() % 10;
    cout << q << "\n";
    for (int k = 0; k < q; k++) {
        int r = rng() % 6;
        long long idx = r == 0 ? -1 : r == 1 ? n : r == 2 ? (rng() % 2 ? INT_MIN : INT_MAX) : (long long)(rng() % (n + 3)) - 1;
        cout << idx << (k + 1 < q ? ' ' : '\n');
    }
}
