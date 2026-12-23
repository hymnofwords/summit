#include <iostream>
#include <set>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    long long total = 0;
    for (int l = 0; l < n; ++l) {
        std::set<int> seen;
        for (int r = l; r < n; ++r) {
            seen.insert(a[r]);
            total += static_cast<long long>(seen.size());
        }
    }
    std::cout << total << '\n';
}
