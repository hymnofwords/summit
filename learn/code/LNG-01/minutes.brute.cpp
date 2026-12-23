// Brute for "Practice log": store everything, sort, and read the answers off the sorted list.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> v(n);
    for (auto& x : v) std::cin >> x;
    std::sort(v.begin(), v.end());
    std::cout << std::accumulate(v.begin(), v.end(), 0LL) << " " << v.back() << "\n";
}
