// CON-01.05 Wrong answer: the fee is computed in int, and 3 * (returned - due) does not fit.
#include <iostream>
int main() {
    int n;
    std::cin >> n;
    long long total = 0;
    for (int i = 0; i < n; i++) {
        int due, returned;
        std::cin >> due >> returned;
        if (returned > due) {
            int fee = 3 * (returned - due);       // overflows when the gap is above 715827882 days
            if (fee > 40) fee = 40;
            total += fee;
        }
    }
    std::cout << total << "\n";
    return 0;
}
