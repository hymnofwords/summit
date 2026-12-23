#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    std::sort(a.begin(), a.end());
    std::cout << a[k] << '\n';
}
