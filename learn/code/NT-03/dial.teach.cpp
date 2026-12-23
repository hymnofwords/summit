// The safe dial, teaching version.
// Input: m and n, then n turns t_i (|t_i| <= 10^18; positive = clockwise, negative = back). The dial has positions 0..m-1 (m <= 10^9)
// and starts at 0. Output: the final position, and how many times the dial shows 0 after a turn.
#include <iostream>

// [region solve]
// Bring one turn into 0..m-1. In C++ the sign of t % m follows t, so a negative turn gives a negative
// remainder in (-m, 0]; adding m and reducing again lands it in 0..m-1.
long long normalise(long long t, long long m) {
    return (t % m + m) % m;
}

// One step: position + turn. Both are in 0..m-1, so the sum is below 2m and one subtraction is enough.
long long turn(long long position, long long t, long long m) {
    long long sum = position + normalise(t, m);
    return sum >= m ? sum - m : sum;
}
// [endregion]

int main() {
    long long m;
    int n;
    std::cin >> m >> n;
    long long position = 0;
    int zeros = 0;
    for (int i = 0; i < n; ++i) {
        long long t;
        std::cin >> t;
        position = turn(position, t, m);
        zeros += position == 0;
    }
    std::cout << position << " " << zeros << "\n";
}
