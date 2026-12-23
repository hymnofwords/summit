// ADH-01.04 worked example "From 1 to n by doubling and adding one", teaching version.
// Input: n (1 <= n <= 10^18). Start at 1. One move either doubles the number or adds 1 to it.
// Print the fewest moves that reach exactly n.
#include <iostream>

// [region backwards]
long long fewestMoves(long long n) {
    long long moves = 0;
    while (n > 1) {          // walk back from n to 1
        if (n % 2 == 0) n /= 2;   // an even number: undo a doubling
        else n -= 1;              // an odd number above 1 can only come from n - 1
        moves++;
    }
    return moves;
}
// [endregion]

int main() {
    long long n;
    std::cin >> n;
    std::cout << fewestMoves(n) << '\n';
    return 0;
}
