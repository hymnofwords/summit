// "Registered badges": n registered badge numbers (in any order), then q badges scanned at the door.
// For each scan print "yes" if the badge is registered, otherwise "no".
#include <algorithm>
#include <iostream>
#include <vector>

bool isRegistered(const std::vector<long long>& sorted, long long badge) {
    int lo = 0, hi = (int)sorted.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (sorted[mid] == badge) return true;
        if (sorted[mid] < badge) lo = mid + 1; else hi = mid - 1;
    }
    return false;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> badges(n);
    for (auto& b : badges) std::cin >> b;
    // [region fast]
    std::sort(badges.begin(), badges.end());          // once: O(n log n)
    for (int k = 0; k < q; k++) {                      // q searches: O(log n) each
        long long scan;
        std::cin >> scan;
        std::cout << (isRegistered(badges, scan) ? "yes" : "no") << '\n';
    }
    // [endregion]
    return 0;
}
