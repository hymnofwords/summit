#include <bits/stdc++.h>
using namespace std;
int n, k;
vector<int> req;
int go(int i, vector<int> cache) {                           // try every eviction on every miss
    if (i == n) return 0;
    if (find(cache.begin(), cache.end(), req[i]) != cache.end()) return go(i + 1, cache);
    if ((int)cache.size() < k) { cache.push_back(req[i]); return 1 + go(i + 1, cache); }
    int best = INT_MAX;
    for (int j = 0; j < k; ++j) {
        vector<int> c = cache;
        c[j] = req[i];
        best = min(best, 1 + go(i + 1, c));
    }
    return best;
}
int main() {
    scanf("%d %d", &k, &n);
    req.resize(n);
    for (int& x : req) scanf("%d", &x);
    printf("%d\n", go(0, {}));
}
