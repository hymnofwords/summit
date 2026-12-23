#include <bits/stdc++.h>
using namespace std;
// [region teach]
struct Road { int a, b, price; };

// fewest vouchers needed to get from town 1 to town n with a pass of the given level
int vouchersNeeded(int n, const vector<vector<pair<int, int>>>& near, int level) {
    vector<int> used(n + 1, INT_MAX);
    deque<int> line{1};
    used[1] = 0;
    while (!line.empty()) {
        int town = line.front();
        line.pop_front();
        for (auto [next, price] : near[town]) {
            int step = price > level ? 1 : 0;          // a road above the level costs one voucher
            if (used[town] + step < used[next]) {
                used[next] = used[town] + step;
                if (step == 0) line.push_front(next);  // same cost: handle it before anything dearer
                else line.push_back(next);
            }
        }
    }
    return used[n];                                    // INT_MAX when town n cannot be reached at all
}

int cheapestPass(int n, int vouchers, const vector<Road>& roads) {
    vector<vector<pair<int, int>>> near(n + 1);
    vector<int> levels{0};                             // only 0 and the road prices can be the answer
    for (auto [a, b, price] : roads) {
        near[a].push_back({b, price});
        near[b].push_back({a, price});
        levels.push_back(price);
    }
    sort(levels.begin(), levels.end());
    if (vouchersNeeded(n, near, levels.back()) == INT_MAX) return -1;
    int low = 0, high = levels.size() - 1;             // levels[high] always works
    while (low < high) {
        int mid = (low + high) / 2;
        if (vouchersNeeded(n, near, levels[mid]) <= vouchers) high = mid;
        else low = mid + 1;
    }
    return levels[low];
}
// [endregion]
int main() {
    vector<Road> roads{{1, 2, 5}, {2, 4, 6}, {1, 3, 2}, {3, 4, 9}};
    vector<vector<pair<int, int>>> near(5);
    for (auto [a, b, price] : roads) near[a].push_back({b, price}), near[b].push_back({a, price});
    puts("Four towns, one voucher, roads 1-2 at 5, 2-4 at 6, 1-3 at 2, 3-4 at 9.\n");
    puts("| pass level | vouchers needed | enough with 1? |\n|:---:|:---:|:---:|");
    for (int level : {0, 2, 5, 6, 9}) {
        int need = vouchersNeeded(4, near, level);
        printf("| %d | %d | %s |\n", level, need, need <= 1 ? "yes" : "no");
    }
}
