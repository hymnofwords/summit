#include <algorithm>
#include <array>
#include <iostream>
#include <set>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<std::set<int>> near(n);
    auto join = [&](int a, int b) { near[a].insert(b), near[b].insert(a); };
    for (int i = 0; i < n; ++i) join(i, (i + 1) % n);
    for (int i = 0; i < n - 3; ++i) {
        int a, b;
        std::cin >> a >> b;
        join(a, b);
    }
    std::vector<int> ready;
    for (int i = 0; i < n; ++i)
        if (near[i].size() == 2) ready.push_back(i);
    std::vector<std::array<int, 3>> cut;  // tip, and its two neighbours
    std::vector<char> gone(n, 0);
    for (int left = n; left > 3; --left) {
        int v = ready.back();
        ready.pop_back();
        int a = *near[v].begin(), b = *near[v].rbegin();
        cut.push_back({v, a, b});
        gone[v] = 1;
        for (int u : {a, b}) {
            near[u].erase(v);
            if (near[u].size() == 2) ready.push_back(u);
        }
    }
    std::vector<int> colour(n, -1);
    int next = 0;
    for (int i = 0; i < n; ++i)
        if (!gone[i]) colour[i] = next++;
    for (int i = (int)cut.size() - 1; i >= 0; --i) colour[cut[i][0]] = 3 - colour[cut[i][1]] - colour[cut[i][2]];
    std::vector<int> group[3];
    for (int i = 0; i < n; ++i) group[colour[i]].push_back(i);
    int best = 0;
    for (int c = 1; c < 3; ++c)  // smaller first, then the one holding the lowest corner
        if (group[c].size() < group[best].size() || (group[c].size() == group[best].size() && group[c][0] < group[best][0]))
            best = c;
    std::cout << group[best].size() << '\n';
    for (int v : group[best]) std::cout << v << ' ';
    std::cout << '\n';
}
