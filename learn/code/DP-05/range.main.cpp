#include <iostream>
#include "sevens.hpp"
// [region range]
// Numbers in [a, b] with exactly k sevens, 0 <= a <= b.
long long in_range(long long a, long long b, int k) {
    long long upto_b = count_sevens(b, k);
    long long below_a = a == 0 ? 0 : count_sevens(a - 1, k);  // there is nothing below 0
    return upto_b - below_a;
}
// [endregion]
int main() {
    long long a, b; int k;
    std::cin >> a >> b >> k;
    std::cout << in_range(a, b, k) << '\n';
}
