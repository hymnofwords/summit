#include <iostream>
#include <string>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> w(n);
    for (auto& s : w) std::cin >> s;
    for (const auto& s : w) {
        int len = static_cast<int>(s.size()), best = len;
        for (int k = 1; k <= len; ++k) {
            int same = 0;
            for (const auto& o : w)
                if (o.compare(0, k, s, 0, k) == 0) ++same;
            if (same == 1) best = std::min(best, k + 1);
        }
        std::cout << best << "\n";
    }
}
