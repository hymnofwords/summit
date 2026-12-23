// Example: how many days were warmer than the week's average? Teaching version.
// Input: n (1 <= n <= 100), then n temperatures between -10^9 and 10^9.
// Output: the number of days strictly above the average, then their indices (or "-" if none).
#include <iostream>

const int MAX_N = 100;
long long temps[MAX_N];

int main() {
    int n;
    std::cin >> n;
    long long sum = 0;
    for (int i = 0; i < n; i++) {        // pass 1: store every value and add it up
        std::cin >> temps[i];
        sum += temps[i];
    }
    // [region compare]
    // "temps[i] > sum / n" would use a fraction. Multiply both sides by n (n > 0)
    // and the test stays exact with whole numbers: temps[i] * n > sum.
    int count = 0;
    for (int i = 0; i < n; i++) {        // pass 2: compare each stored value with the average
        if (temps[i] * n > sum) count++;
    }
    // [endregion]
    std::cout << count << '\n';
    bool first = true;
    for (int i = 0; i < n; i++) {
        if (temps[i] * n > sum) {
            std::cout << (first ? "" : " ") << i;
            first = false;
        }
    }
    std::cout << (first ? "-" : "") << '\n';
    return 0;
}
