// Prints the traces for CON-01.02.
//   sample    the sample of "Library returns" worked by hand, book by book
//   overflow  what 3 * (returned - due) becomes when it is kept in a 32-bit int
#include <climits>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string part;
    std::cin >> part;
    if (part == "sample") {
        std::vector<long long> due = {10, 10, 5, 7}, ret = {9, 12, 25, 7};
        long long total = 0;
        std::printf("| Book | Due day | Returned | Days late | 3 coins a day | Fee after the 40-coin cap | Total so far |\n|---:|---:|---:|---:|---:|---:|---:|\n");
        for (size_t i = 0; i < due.size(); i++) {
            long long late = ret[i] > due[i] ? ret[i] - due[i] : 0;
            long long raw = 3 * late, fee = raw > 40 ? 40 : raw;
            total += fee;
            std::printf("| %zu | %lld | %lld | %lld | %lld | %lld | %lld |\n", i + 1, due[i], ret[i], late, raw, fee, total);
        }
        std::printf("\nThe program must print %lld.\n", total);
    } else if (part == "overflow") {
        long long due = 1, ret = 1000000000;
        long long exact = 3 * (ret - due);
        int wrapped = (int)exact;               // C++20: converting to int keeps the low 32 bits, like a 32-bit multiply does
        int capped = wrapped > 40 ? 40 : wrapped;
        std::printf("| Quantity | Value |\n|---|---:|\n");
        std::printf("| Days late (returned 1000000000, due 1) | %lld |\n", ret - due);
        std::printf("| 3 coins a day, exact | %lld |\n", exact);
        std::printf("| Largest value an int can hold | %d |\n", INT_MAX);
        std::printf("| The same product squeezed into an int | %d |\n", wrapped);
        std::printf("| After \"if (fee > 40) fee = 40\" | %d |\n", capped);
        std::printf("| Correct fee | %d |\n", 40);
    }
    return 0;
}
