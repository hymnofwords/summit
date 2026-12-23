// Doors in a corridor, teaching version.
// Input: n. A corridor has n closed doors. Pass number 1 flips every door, pass 2 flips every second door, pass 3
// every third door, and so on up to pass n. Output how many doors are open at the end.
#include <cmath>
#include <iostream>
using namespace std;
// [region solve]
long long openDoors(long long n) {
    // Door d is flipped once for every divisor of d. Divisors come in pairs (a, d / a), so the count is even
    // unless a pair collapses to a == d / a, which happens only when d is a perfect square. Even flips leave the
    // door closed; so the open doors are exactly the squares 1, 4, 9, ... up to n.
    long long s = (long long)sqrtl((long double)n);
    while (s * s > n) --s;
    while ((s + 1) * (s + 1) <= n) ++s;
    return s;
}
// [endregion]

int main() {
    long long n;
    cin >> n;
    cout << openDoors(n) << "\n";
}
