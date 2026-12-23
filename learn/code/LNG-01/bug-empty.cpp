#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> a;                          // bug: should be a(n)
    for (int i = 0; i < n; i++) std::cin >> a[i];
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    std::cout << sum << "\n";
}
