// Arrays, teaching version.
// Reads n temperatures (1 <= n <= 100, each between -10^9 and 10^9),
// prints them in reverse order, then prints their sum.
#include <iostream>

const int MAX_N = 100;          // the largest n the statement allows
int temps[MAX_N + 5];           // global array: every element starts at 0
                                // (+5 is a small safety buffer, never relied on)

int main() {
    int n;
    std::cin >> n;              // how many values follow

    // [region read]
    for (int i = 0; i < n; i++) {   // indices 0, 1, ..., n - 1: exactly n boxes
        std::cin >> temps[i];       // fill box i
    }
    // [endregion]

    // [region reverse]
    for (int i = n - 1; i >= 0; i--) {  // walk from the last box back to box 0
        std::cout << temps[i];
        if (i > 0) std::cout << ' ';    // a space between values, none at the end
    }
    std::cout << '\n';
    // [endregion]

    long long sum = 0;          // 100 values of 10^9 reach 10^11: too big for int
    for (int i = 0; i < n; i++) {
        sum += temps[i];
    }
    std::cout << sum << '\n';
    return 0;
}
