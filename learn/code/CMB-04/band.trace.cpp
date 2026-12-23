#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Permutations of 1..4 in which each value moves at most one place.\n\n| position | choices kept (values used so far) | ways |\n|:---:|:---|:---:|\n");
    map<set<int>, int> dp{{{}, 1}};
    for (int i = 1; i <= 4; ++i) {
        map<set<int>, int> nx;
        for (auto& [used, w] : dp)
            for (int v = max(1, i - 1); v <= min(4, i + 1); ++v) {
                if (used.count(v)) continue;
                set<int> u = used; u.insert(v);
                if (i - 1 >= 1 && !u.count(i - 1)) continue;
                nx[u] += w;
            }
        dp = nx;
        for (auto& [used, w] : dp) {
            string s;
            for (int v : used) s += to_string(v) + " ";
            printf("| %d | used %s| %d |\n", i, s.c_str(), w);
        }
    }
}
