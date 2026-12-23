#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    do {                                                      // lexicographic order, p[0] = 1 comes first
        bool ok = true;
        for (int i = 0; i < n; ++i) if (abs(p[i] - p[(i + 1) % n]) > 2 && n > 1) ok = false;
        if (ok) {
            for (int i = 0; i < n; ++i) printf("%d%c", p[i], i + 1 < n ? ' ' : '\n');
            return 0;
        }
    } while (next_permutation(p.begin(), p.end()));
}
