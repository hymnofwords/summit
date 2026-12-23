#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, M;
    scanf("%d %d", &n, &M);
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    long long count = 0;
    do {
        int d = 0;
        for (int i = 0; i < n; ++i) d += abs(p[i] - (i + 1));
        count += d <= M;
    } while (next_permutation(p.begin(), p.end()));
    printf("%lld\n", count);
}
