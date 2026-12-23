// ADH-01.04 "Pairs with a sum divisible by 3", brute force: every pair. O(n^2).
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    long long count = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if ((a[i] + a[j]) % 3 == 0) count++;
    std::cout << count << '\n';
    return 0;
}
