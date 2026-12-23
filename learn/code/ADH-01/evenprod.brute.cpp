// ADH-01.07 "Even product stretches", brute force: every stretch, tracking only whether an even number is inside. O(n^2).
#include <iostream>
#include <vector>

// [region brute]
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    long long count = 0;
    for (int l = 0; l < n; l++) {
        bool hasEven = false;               // the product itself would overflow; its parity does not
        for (int r = l; r < n; r++) {
            if (a[r] % 2 == 0) hasEven = true;
            if (hasEven) count++;
        }
    }
    std::cout << count << '\n';
    return 0;
}
// [endregion]
