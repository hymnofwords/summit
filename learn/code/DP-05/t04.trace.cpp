#include <iostream>
#include "residue.hpp"
// n = 25, D = 3, wanted remainder 0.
int main() {
    std::cout << "| Tens digit | Remainder after it | Units allowed | Matching units | Numbers | Their sum |\n|---:|---:|---|---|---|---:|\n";
    std::string n = "25";
    long long count = 0, total = 0;
    for (int tens = 0; tens <= 2; ++tens) {
        int top = tens == 2 ? 5 : 9;
        std::string units, numbers;
        long long sum = 0, c = 0;
        for (int u = 0; u <= top; ++u)
            if ((tens + u) % 3 == 0) {
                units += std::to_string(u) + " ";
                numbers += std::to_string(10 * tens + u) + " ";
                sum += 10 * tens + u;
                ++c;
            }
        count += c; total += sum;
        std::cout << "| " << tens << " | " << tens % 3 << " | 0.." << top << " | " << units << "| " << numbers << "| " << sum << " |\n";
    }
    Pair a = Residue(n, 3, 0).go(0, 0, true), b = residue_forward(n, 3, 0);
    std::cout << "\nBy hand: count " << count << ", sum " << total << ". Memo version: " << a.count << " " << a.total
              << ". Forward version: " << b.count << " " << b.total << ".\n\n";
    Residue mem("99999", 3, 0);
    mem.go(0, 0, true);
    std::cout << "| Position in 99999 | Remainder | Count | Sum of suffixes |\n|---:|---:|---:|---:|\n";
    for (int pos = 4; pos >= 3; --pos)
        for (int rem = 0; rem < 3; ++rem) {
            Pair p = mem.go(pos, rem, false);
            std::cout << "| " << pos << " | " << rem << " | " << p.count << " | " << p.total << " |\n";
        }
}
