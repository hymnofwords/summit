#include <bits/stdc++.h>
using namespace std;
// Exploring the numbers reachable from 1 with x -> 2x and x -> x + 3, limit 20, without storing any edges.
int main() {
    int limit = 20;
    vector<char> seen(limit + 1, 0);
    vector<int> order = {1};
    seen[1] = 1;
    printf("limit 20; moves: x to 2x, x to x + 3 (only while the result is at most 20)\n\n| step | number taken | its neighbours (computed now) | new ones | found so far |\n|---:|---:|:---|:---|---:|\n");
    int step = 0;
    for (size_t head = 0; head < order.size(); ++head) {
        int x = order[head];
        string nb, fresh;
        for (int y : {2 * x, x + 3}) {
            if (y > limit) continue;
            nb += (nb.empty() ? "" : ", ") + to_string(y);
            if (!seen[y]) { seen[y] = 1; order.push_back(y); fresh += (fresh.empty() ? "" : ", ") + to_string(y); }
        }
        printf("| %d | %d | %s | %s | %d |\n", ++step, x, nb.empty() ? "none" : nb.c_str(), fresh.empty() ? "none" : fresh.c_str(), (int)order.size());
    }
    printf("\nReached %d numbers: ", (int)order.size());
    vector<int> sorted = order; sort(sorted.begin(), sorted.end());
    for (int x : sorted) printf("%d ", x);
    printf("\n");
}
