#include <iostream>
#include "neighbours.hpp"
int main() {
    auto w = neighbour_table(4);
    std::cout << "| Digits left | After any digit | With nothing forbidden |\n|---:|---:|---:|\n";
    for (int len = 0; len <= 4; ++len) std::cout << "| " << len << " | " << w[len][3] << " | " << w[len][10] << " |\n";
    long long k = 100;
    std::cout << "\nSearching for number k = " << k << ".\n\n| Step | Candidate | Block size | Decision | k afterwards |\n|---|---|---:|---|---:|\n";
    for (int len = 1; len <= 4; ++len) {
        long long block = 9 * w[len - 1][1];
        if (k > block) {
            k -= block;
            std::cout << "| length | all " << len << "-digit numbers | " << block << " | skip | " << k << " |\n";
            continue;
        }
        std::cout << "| length | all " << len << "-digit numbers | " << block << " | it is here | " << k << " |\n";
        std::string s;
        int prev = 10;
        for (int left = len; left > 0; --left) {
            for (int d = left == len ? 1 : 0; d <= 9; ++d) {
                if (d == prev) { std::cout << "| digit | " << s << d << " | 0 | repeats, skip | " << k << " |\n"; continue; }
                long long b = w[left - 1][d];
                if (k > b) { k -= b; std::cout << "| digit | " << s << d << std::string(left - 1, '*') << " | " << b << " | skip | " << k << " |\n"; continue; }
                s += char('0' + d);
                prev = d;
                std::cout << "| digit | " << s << std::string(left - 1, '*') << " | " << b << " | take " << d << " | " << k << " |\n";
                break;
            }
        }
        std::cout << "\nThe 100th number is " << s << ". The function returns " << kth_number(100) << ".\n";
        break;
    }
}
