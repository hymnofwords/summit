#include <iostream>
#include <map>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::map<int, std::vector<int>> where;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        where[x].push_back(i);
    }
    long long total = 0;
    for (auto& [value, at] : where) {
        int c = static_cast<int>(at.size());
        for (int k = 0; k < c; ++k) {
            long long before = k > 0 ? at[k - 1] : -1;
            long long after = k + 1 < c ? at[k + 1] : n;
            total += (at[k] - before) * (after - at[k]);
        }
    }
    std::cout << total << '\n';
}
