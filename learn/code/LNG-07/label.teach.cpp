#include <iostream>
using namespace std;

int main() {
    long long remaining;
    cin >> remaining;
    int digits = 0, total = 0;
    int weight = 1;  // Start at the units place.
    do {
        int digit = remaining % 10;
        total += weight * digit;
        ++digits;                 // Even zero occupies one position.
        remaining /= 10;          // Remove exactly the digit we used.
        weight = 4 - weight;      // Swap 1 and 3.
    } while (remaining > 0);

    int check = (10 - total % 10) % 10;
    cout << digits << ' ' << check << '\n';
}
