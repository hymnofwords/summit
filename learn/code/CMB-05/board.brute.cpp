#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> self(n), next(n), chair(n), count(n + 1, 0);
    for (int& x : self) std::cin >> x;
    for (int& x : next) std::cin >> x;
    std::iota(chair.begin(), chair.end(), 0);
    do {
        int bad = 0;
        for (int i = 0; i < n; ++i)
            bad += (chair[i] == i && self[i]) || (i + 1 < n && chair[i] == i + 1 && next[i]);
        ++count[bad];
    } while (std::next_permutation(chair.begin(), chair.end()));
    for (int v : count) std::cout << v << ' ';
    std::cout << '\n';
}
