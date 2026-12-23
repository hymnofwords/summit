#include <iostream>

// Adds 1 + 2 + ... + n by calling itself n times, so n calls wait on the stack at once.
long long sumTo(int n) {
    volatile char notes[64];                     // each waiting call keeps some notes, as real functions do
    notes[0] = (char)n;
    if (n == 0) return 0;
    return sumTo(n - 1) + n + notes[0] - notes[0];
}

int main() {
    int n;
    std::cin >> n;
    std::cout << sumTo(n) << "\n";
}
