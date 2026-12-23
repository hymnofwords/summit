// Every order of the words; append each with the largest overlap, skip it if already there.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> words(n);
    for (auto& w : words) std::cin >> w;
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::size_t best = 1000000;
    do {
        std::string banner;
        for (int i : order) {
            const std::string& w = words[i];
            if (banner.find(w) != std::string::npos) continue;
            std::size_t overlap = std::min(banner.size(), w.size());
            while (overlap > 0 && banner.substr(banner.size() - overlap) != w.substr(0, overlap)) --overlap;
            banner += w.substr(overlap);
        }
        best = std::min(best, banner.size());
    } while (std::next_permutation(order.begin(), order.end()));
    std::cout << best << '\n';
}
