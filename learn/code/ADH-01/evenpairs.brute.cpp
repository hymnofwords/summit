// ADH-01.01 "Even-sum pairs", brute force: tries every pair. O(n^2).
#include <iostream>
#include <vector>

// [region brute]
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    long long count = 0;                   // long long: the answer can pass 2^31
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)    // j > i: each pair once
            if ((a[i] + a[j]) % 2 == 0) count++;
    std::cout << count << '\n';
    return 0;
}
// [endregion]
