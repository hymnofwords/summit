// CON-01.05 Memory limit exceeded: one counter for every possible day number, 1 to 10^9.
// Never run on purpose: it asks for about 4 GB.
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> booksDueOn(1000000001, 0);   // 1,000,000,001 ints of 4 bytes each
    for (int i = 0; i < n; i++) {
        int due, returned;
        std::cin >> due >> returned;
        booksDueOn[due]++;
    }
    int busiest = 0;
    for (int c : booksDueOn) if (c > busiest) busiest = c;
    std::cout << busiest << "\n";
    return 0;
}
