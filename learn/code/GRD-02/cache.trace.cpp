#include <bits/stdc++.h>
using namespace std;
// Cache of 3 pages, requests 1 2 3 4 1 2 5 1 2 3 4 5. On a miss with a full cache, evict the page requested farthest in the future.
int main() {
    vector<int> r = {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5};
    int n = (int)r.size(), k = 3, misses = 0;
    vector<int> cache;
    cout << "| request | hit or miss | evicted | next use of each cached page before the eviction | cache after |\n|---:|---|---|---|---|\n";
    for (int i = 0; i < n; ++i) {
        bool hit = find(cache.begin(), cache.end(), r[i]) != cache.end();
        string evicted = "-", info = "-";
        if (!hit) {
            ++misses;
            if ((int)cache.size() < k) cache.push_back(r[i]);
            else {
                int victim = 0, far = -1;
                info.clear();
                for (int j = 0; j < k; ++j) {
                    int when = (int)(find(r.begin() + i + 1, r.end(), cache[j]) - r.begin());
                    info += to_string(cache[j]) + ": " + (when == n ? string("never") : "request " + to_string(when + 1)) + "; ";
                    if (when > far) { far = when; victim = j; }
                }
                evicted = to_string(cache[victim]);
                cache[victim] = r[i];
            }
        }
        string c;
        for (int x : cache) c += to_string(x) + " ";
        cout << "| " << i + 1 << " (page " << r[i] << ") | " << (hit ? "hit" : "miss") << " | " << evicted << " | " << info << " | " << c << " |\n";
    }
    cout << "\nMisses: " << misses << " out of " << n << " requests.\n";
}
