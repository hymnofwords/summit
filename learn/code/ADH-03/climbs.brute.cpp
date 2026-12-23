#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    do {
        int a = 0;
        for (int i = 0; i + 1 < n; ++i) a += p[i] < p[i + 1];
        if (a == k) {
            for (int i = 0; i < n; ++i) printf("%d%c", p[i], i + 1 < n ? ' ' : '\n');
            return 0;
        }
    } while (next_permutation(p.begin(), p.end()));
    printf("-1\n");
}
