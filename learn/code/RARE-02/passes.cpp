#include <iostream>
#include "iterative.hpp"

// [region family]
// Source 0, a two-way corridor 1..k, and a second door from the source to the far end k.
int main() {
    std::cout << "corridor length, passes over all vertices\n";
    for (int k : {4, 8, 100, 1000}) {
        std::vector<std::vector<int>> out(k + 1);
        out[0] = {1, k};
        for (int i = 1; i < k; ++i) out[i].push_back(i + 1), out[i + 1].push_back(i);
        long long passes = 0;
        iterative_dominators(out, 0, &passes);
        std::cout << k << ' ' << passes << '\n';
    }
}
// [endregion]
