// ADH-01.05 "The two biggest numbers", brute force: every pair. O(n^2).
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    long long best = a[0] * a[1];
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i] * a[j] > best) best = a[i] * a[j];
    std::cout << best << '\n';
    return 0;
}
