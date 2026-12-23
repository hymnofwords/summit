// Example: keep the even numbers. Teaching version.
// Input: integers (each between -10^9 and 10^9) until the end of the input. The count is not given.
// Output: how many were even, then the even ones from last to first (or "none").
#include <iostream>
#include <vector>

int main() {
    // [region collect]
    std::vector<long long> evens;          // starts empty: size 0
    long long x;
    while (std::cin >> x) {                // stops when there is nothing left to read
        if (x % 2 == 0) {                  // also true for negative even numbers: -4 % 2 == 0
            evens.push_back(x);            // the vector grows by one
        }
    }
    // [endregion]
    std::cout << evens.size() << '\n';
    if (evens.empty()) {
        std::cout << "none\n";
        return 0;
    }
    // size() is unsigned. Convert it to int once, so that "i >= 0" works.
    int count = static_cast<int>(evens.size());
    for (int i = count - 1; i >= 0; i--) {
        std::cout << evens[i] << (i > 0 ? ' ' : '\n');
    }
    return 0;
}
