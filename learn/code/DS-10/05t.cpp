#include <iostream>
#include "valtree.hpp"
int main() {
    std::vector<int> items = {40, 10, 30, 10, 50};
    ValueTree t({10, 20, 30, 40, 50, 60, 70, 80});
    for (int v : items) t.change(v, 1);
    int k = 4, node = 1;
    long long total = 0;
    std::cout << "| At node | Still to take | Left child count | Left child sum | Move | Banked total |\n|---|---|---|---|---|---|\n";
    while (node < t.size) {
        int here = node, need = k;
        node *= 2;
        int c = t.cnt[node];
        long long s = t.sum[node];
        std::string move = "go left";
        if (c <= k) { k -= c; total += s; ++node; move = "take left, go right"; }
        std::cout << "| " << here << " | " << need << " | " << c << " | " << s << " | " << move << " | " << total << " |\n";
    }
    std::cout << "| " << node << " (value " << t.value[node - t.size] << ") | " << k << " | — | — | add " << k << " × "
              << t.value[node - t.size] << " | " << total + static_cast<long long>(k) * t.value[node - t.size] << " |\n";
}
