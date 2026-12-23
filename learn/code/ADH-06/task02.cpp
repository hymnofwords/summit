#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, f;
    cin >> n >> f;
    if (f == n - 1) { puts("NO"); return 0; }
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    int m = n - f;                                  // positions that must move
    int i = f;
    for (; m - (i - f) >= 2 && m - (i - f) != 3; i += 2) swap(p[i], p[i + 1]);
    if (n - i == 3) rotate(p.begin() + i, p.begin() + i + 1, p.end());
    for (int x : p) printf("%d ", x);
    puts("");
}
