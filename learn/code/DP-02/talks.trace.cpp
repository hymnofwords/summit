#include <bits/stdc++.h>
using namespace std;
struct T { int s, e, p; };
int main() {
    vector<T> t = {{9, 12, 6}, {10, 14, 8}, {13, 16, 5}, {9, 11, 3}, {15, 19, 9}, {17, 20, 4}};
    int g = 1;
    sort(t.begin(), t.end(), [](const T& x, const T& y) { return x.e < y.e; });
    vector<int> ends;
    for (auto& x : t) ends.push_back(x.e);
    vector<int> best(t.size() + 1, 0);
    printf("Talks (start, end, profit) sorted by end time, with a gap of %d minute between talks. `before` is the number of talks in the sorted list that end at or before (start - gap).\n\n| i | talk | before | skip it: best[i-1] | take it: best[before] + profit | best[i] |\n|:---:|:---|:---:|:---:|:---:|:---:|\n", g);
    for (size_t i = 1; i <= t.size(); ++i) {
        int before = upper_bound(ends.begin(), ends.end(), t[i - 1].s - g) - ends.begin();
        int take = best[before] + t[i - 1].p;
        best[i] = max(best[i - 1], take);
        printf("| %zu | %d to %d, profit %d | %d | %d | %d + %d = %d | %d |\n", i, t[i - 1].s, t[i - 1].e, t[i - 1].p, before, best[i - 1], best[before], t[i - 1].p, take, best[i]);
    }
    printf("\nThe best total profit is %d.\n", best[t.size()]);
}
