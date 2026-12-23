// Prints the trace for SRC-03.02: counting pairs with total <= budget, one upper_bound per item.
#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    std::vector<long long> price = {7, 3, 12, 5, 9};
    long long budget = 15;
    std::sort(price.begin(), price.end());
    int n = (int)price.size();
    std::cout << "Sorted prices: ";
    for (int i = 0; i < n; i++) std::cout << price[i] << (i + 1 < n ? " " : "\n\n");
    std::cout << "| i | price[i] | room = " << budget << " − price[i] | partners searched (indices) | upper_bound(room) | partners that fit | count |\n|---:|---:|---:|---|---:|---|---:|\n";
    long long pairs = 0;
    for (int i = 0; i < n; i++) {
        long long room = budget - price[i];
        auto first = price.begin() + i + 1;
        auto stop = std::upper_bound(first, price.end(), room);
        long long c = stop - first;
        pairs += c;
        std::cout << "| " << i << " | " << price[i] << " | " << room << " | ";
        if (i + 1 < n) std::cout << i + 1 << " to " << n - 1; else std::cout << "none";
        std::cout << " | " << (stop - price.begin()) << " | ";
        if (c == 0) std::cout << "none";
        for (auto it = first; it != stop; ++it) std::cout << *it << (it + 1 != stop ? ", " : "");
        std::cout << " | " << c << " |\n";
    }
    std::cout << "\nTotal: " << pairs << " pairs.\n";
}
