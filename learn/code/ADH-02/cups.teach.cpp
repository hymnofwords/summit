#include <bits/stdc++.h>
using namespace std;

// Cups in a row. S a b swaps the cups at positions a and b. R k moves the first k cups to the back.
// The cups never move: only a start marker does, so a rotation costs one step.
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<int> cup(n);
    iota(cup.begin(), cup.end(), 1);
    long long start = 0;                       // storage index of position 1
    while (q--) {
        char kind;
        scanf(" %c", &kind);
        if (kind == 'S') {
            long long a, b;
            scanf("%lld %lld", &a, &b);
            swap(cup[(start + a - 1) % n], cup[(start + b - 1) % n]);
        } else {
            long long k;
            scanf("%lld", &k);
            start = (start + k) % n;           // k may be huge: only k mod n matters
        }
    }
    for (int i = 0; i < n; ++i) printf("%d%c", cup[(start + i) % n], i + 1 < n ? ' ' : '\n');
}
