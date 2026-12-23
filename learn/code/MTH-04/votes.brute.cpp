#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    std::sort(a.begin(), a.end());
    int answer = -1;
    if (n && std::count(a.begin(), a.end(), a[n / 2]) * 2 > n) answer = a[n / 2];
    std::cout << answer << '\n';
}
