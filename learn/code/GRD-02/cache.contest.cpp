#include <bits/stdc++.h>
using namespace std;
int main() {
    int k, n;
    scanf("%d %d", &k, &n);
    vector<int> r(n);
    for (int& x : r) scanf("%d", &x);
    // [region snippet]
    // O(n k): on a miss with a full cache, scan forward for each cached page.
    vector<int> cache;
    int misses = 0;
    for (int i = 0; i < n; ++i) {
        if (find(cache.begin(), cache.end(), r[i]) != cache.end()) continue;
        ++misses;
        if ((int)cache.size() < k) { cache.push_back(r[i]); continue; }
        int victim = 0, far = -1;
        for (int j = 0; j < k; ++j) {
            int when = (int)(find(r.begin() + i + 1, r.end(), cache[j]) - r.begin());   // n if never requested again
            if (when > far) { far = when; victim = j; }
        }
        cache[victim] = r[i];
    }
    printf("%d\n", misses);
    // [endregion]
}
