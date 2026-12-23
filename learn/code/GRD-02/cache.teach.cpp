// cache: a cache holds k pages. A request for a page that is in the cache is a hit. A request for a page that is not in it is a miss: the page is
// loaded, and if the cache is full one page must be thrown out first. The cache starts empty. Given all n requests in advance, print the
// smallest possible number of misses.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
// Farthest in the future: on a miss with a full cache, evict the page whose next request is the latest (or that is never requested again).
int fewestMisses(int k, const vector<int>& req) {
    int n = (int)req.size();
    vector<int> nextUse(n);                                  // nextUse[i] = index of the next request of the page req[i] (n if none)
    map<int, int> seen;
    for (int i = n - 1; i >= 0; --i) {
        auto it = seen.find(req[i]);
        nextUse[i] = it == seen.end() ? n : it->second;
        seen[req[i]] = i;
    }
    set<pair<int, int>> cache;                               // (next use, page); the largest element is the best one to evict
    map<int, int> when;                                      // page -> its current next use, so that we can find its entry
    int misses = 0;
    for (int i = 0; i < n; ++i) {
        int page = req[i];
        auto it = when.find(page);
        if (it != when.end()) {
            cache.erase({it->second, page});                 // hit: refresh the page's next use
        } else {
            ++misses;
            if ((int)cache.size() == k) {
                auto victim = *cache.rbegin();
                cache.erase(victim);
                when.erase(victim.second);
            }
        }
        cache.insert({nextUse[i], page});
        when[page] = nextUse[i];
    }
    return misses;
}
// [endregion]

int main() {
    int k, n;
    scanf("%d %d", &k, &n);
    vector<int> req(n);
    for (int& x : req) scanf("%d", &x);
    printf("%d\n", fewestMisses(k, req));
}
