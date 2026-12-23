// CON-01.01 "Cinema tickets": the price depends on age.
// Under 12 pays 5 coins, 12 to 64 pays 9 coins, 65 and over pays 6 coins.
// Input: n, then n ages. Output: the total price.
// [region tickets]
#include <iostream>

int main() {
    int n;
    std::cin >> n;                 // how many people are in the group
    int total = 0;                 // the bill so far
    for (int i = 0; i < n; i++) {
        int age;
        std::cin >> age;           // the next person's age
        if (age < 12) {
            total += 5;            // child price
        } else if (age < 65) {
            total += 9;            // adult price (12 to 64)
        } else {
            total += 6;            // senior price (65 and over)
        }
    }
    std::cout << total << "\n";    // only the answer: no words around it
    return 0;
}
// [endregion]
