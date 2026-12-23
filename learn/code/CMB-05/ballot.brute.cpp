#include <bit>
#include <iostream>
int main() {
    int a, b, t;
    std::cin >> a >> b >> t;
    long long good = 0;
    for (unsigned mask = 0; mask < (1u << (a + b)); ++mask) {
        if (std::popcount(mask) != a) continue;
        int lead = 0;
        bool ok = true;
        for (int i = 0; i < a + b; ++i) {
            lead += ((mask >> i) & 1) ? 1 : -1;
            ok = ok && lead >= -t;
        }
        good += ok;
    }
    std::cout << good << '\n';
}
