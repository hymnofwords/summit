#include <iostream>
#include <set>
#include <string>
int main() {
    int n;
    std::cin >> n;
    std::set<std::string> d;
    for (int i = 0; i < n; ++i) {
        std::string w;
        std::cin >> w;
        d.insert(w);
    }
    std::string t;
    std::cin >> t;
    int m = static_cast<int>(t.size()), total = 0;
    for (int mask = 0; mask < (1 << (m - 1)); ++mask) {
        bool good = true;
        int start = 0;
        for (int i = 0; i < m && good; ++i)
            if (i == m - 1 || (mask >> i & 1)) {
                good = d.count(t.substr(start, i + 1 - start)) > 0;
                start = i + 1;
            }
        total += good;
    }
    std::cout << total % 1000000007 << "\n";
}
