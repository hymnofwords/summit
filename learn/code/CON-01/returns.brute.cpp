// Different method: walk through the late days one by one, adding 3 coins and never passing 40.
#include <algorithm>
#include <iostream>
int main() {
    int n;
    std::cin >> n;
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long long d, r;
        std::cin >> d >> r;
        long long late = r - d, fee = 0;
        for (long long k = 0; k < late && k < 100; k++) fee = std::min(fee + 3, 40LL);   // after 14 days the fee is stuck at 40
        total += fee;
    }
    std::cout << total << "\n";
}
