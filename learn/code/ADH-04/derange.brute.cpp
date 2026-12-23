#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    do {                                                      // permutations come in lexicographic order
        bool ok = true;
        for (int i = 0; i < n; ++i) if (p[i] == i + 1) ok = false;
        if (ok) {
            for (int i = 0; i < n; ++i) printf("%d%c", p[i], i + 1 < n ? ' ' : '\n');
            return 0;
        }
    } while (next_permutation(p.begin(), p.end()));
    puts("-1");
}
