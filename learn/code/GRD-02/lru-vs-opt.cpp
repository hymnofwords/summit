#include <bits/stdc++.h>
using namespace std;
// 2000 random request lists of 40 requests over 6 pages, a cache of 3 pages. Farthest in the future against least recently used.
int main() {
    mt19937_64 rng(2027);
    int sets = 2000, n = 40, k = 3;
    long long totalOpt = 0, totalLru = 0;
    int same = 0, worstGap = 0;
    for (int s = 0; s < sets; ++s) {
        vector<int> r(n);
        for (int& x : r) x = 1 + (int)(rng() % 6);
        vector<int> cache;
        int opt = 0;
        for (int i = 0; i < n; ++i) {
            if (find(cache.begin(), cache.end(), r[i]) != cache.end()) continue;
            ++opt;
            if ((int)cache.size() < k) { cache.push_back(r[i]); continue; }
            int victim = 0, far = -1;
            for (int j = 0; j < k; ++j) { int w = (int)(find(r.begin() + i + 1, r.end(), cache[j]) - r.begin()); if (w > far) { far = w; victim = j; } }
            cache[victim] = r[i];
        }
        list<int> order;
        int lru = 0;
        for (int page : r) {
            auto it = find(order.begin(), order.end(), page);
            if (it != order.end()) order.erase(it);
            else { ++lru; if ((int)order.size() == k) order.pop_back(); }
            order.push_front(page);
        }
        totalOpt += opt; totalLru += lru; same += opt == lru; worstGap = max(worstGap, lru - opt);
    }
    printf("request lists: %d (40 requests, 6 pages, cache of 3)\n", sets);
    printf("average misses, farthest in the future: %.2f\n", (double)totalOpt / sets);
    printf("average misses, least recently used:    %.2f\n", (double)totalLru / sets);
    printf("lists where both miss equally often:    %d\n", same);
    printf("largest gap in one list:                %d misses\n", worstGap);
}
