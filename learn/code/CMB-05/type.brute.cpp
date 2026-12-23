#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> want(n + 1, 0);
    int total = 0;
    for (int len = 1; len <= n; ++len) {
        std::cin >> want[len];
        total += len * want[len];
    }
    std::vector<int> p(total);
    std::iota(p.begin(), p.end(), 0);
    long long good = 0;
    do {
        std::vector<int> have(n + 1, 0);
        std::vector<bool> seen(total, false);
        bool ok = true;
        for (int s = 0; s < total; ++s) {
            int len = 0;
            for (int i = s; !seen[i]; i = p[i]) seen[i] = true, ++len;
            if (len > n) ok = false;
            else if (len) ++have[len];
        }
        good += ok && have == want;
    } while (std::next_permutation(p.begin(), p.end()));
    std::cout << good << '\n';
}
