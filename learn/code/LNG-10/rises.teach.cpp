// Example: on how many days did the temperature rise compared with the day before? (fixed version)
// Input: n (1 <= n <= 100), then n temperatures. Output: the number of rises.
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> t(n);
    for (int i = 0; i < n; i++) std::cin >> t[i];
    // [region fixed]
    int rises = 0;
    for (int i = 1; i < n; i++) {        // day i is compared with day i - 1, so i starts at 1
        if (t[i] > t[i - 1]) rises++;    // both indices are always in 0..n-1
    }
    // [endregion]
    std::cout << rises << '\n';
    return 0;
}
