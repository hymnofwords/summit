// LNG-01.06 "Practice log": read n practice sessions (minutes each), print the total and the longest.
// Input: n (1 <= n <= 100000), then n integers between 1 and 600. Output: "total longest" on one line.
// [region minutes]
#include <iostream>

int main() {
    int n;
    std::cin >> n;                       // how many sessions
    long long total = 0;                 // up to 100000 * 600 = 6*10^7, fits either way
    int longest = 0;                     // every session is at least 1 minute
    for (int i = 0; i < n; i++) {
        int minutes;
        std::cin >> minutes;
        total += minutes;
        if (minutes > longest) longest = minutes;
    }
    std::cout << total << " " << longest << "\n";
}
// [endregion]
