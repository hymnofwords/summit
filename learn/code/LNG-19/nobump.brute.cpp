#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long k;
    scanf("%d %lld", &n, &k);
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    long long cnt = 0;
    vector<int> res;
    do {
        bool ok = true;
        for (int i = 0; i + 1 < n; ++i) if (abs(p[i] - p[i + 1]) == 1) ok = false;
        if (ok && ++cnt == k) res = p;
    } while (next_permutation(p.begin(), p.end()));
    printf("%lld\n", cnt);
    if (res.empty()) puts("none");
    else for (int i = 0; i < n; ++i) printf("%d%c", res[i], i + 1 == n ? '\n' : ' ');
}
