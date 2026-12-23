#include <algorithm>
#include <iostream>
#include "strings.hpp"

int main() {
    std::string t, p;
    std::cin >> t >> p;
    const int n = static_cast<int>(t.size()), m = static_cast<int>(p.size());
    std::vector<int> front = z_function(p + '#' + t);
    std::string rt(t.rbegin(), t.rend()), rp(p.rbegin(), p.rend());
    std::vector<int> back = z_function(rp + '#' + rt);
    int count = 0;
    for (int i = 0; i + m <= n; ++i) {
        int pre = front[m + 1 + i];
        int suf = back[m + 1 + (n - m - i)];
        if (pre >= m || pre + suf >= m - 1) ++count;
    }
    std::cout << count << '\n';
}
