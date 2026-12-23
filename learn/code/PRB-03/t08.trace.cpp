#include <cstdio>
#include <string>
#include <vector>
#include "bloom.hpp"
#include "minhash.hpp"
int main() {
    BloomFilter f(16, 3, 2026);
    std::printf("| Inserted key | Positions | Bits afterwards |\n|---:|---|---|\n");
    auto bits = [&] { std::string s; for (bool b : f.bit) s += b ? '1' : '0'; return s; };
    for (int key : {11, 22, 33, 44}) {
        std::printf("| %d | %zu, %zu, %zu | ", key, f.place(key, 0), f.place(key, 1), f.place(key, 2));
        f.insert(key);
        std::printf("`%s` |\n", bits().c_str());
    }
    int ghost = 100;
    while (!f.maybe_contains(ghost)) ++ghost;
    int absent = 100;
    while (f.maybe_contains(absent)) ++absent;
    std::printf("\nKey %d was never inserted, yet its positions %zu, %zu, %zu are all set. Key %d meets a zero and is rejected.\n",
                ghost, f.place(ghost, 0), f.place(ghost, 1), f.place(ghost, 2), absent);
    std::vector<int> a{1, 2, 3, 4, 5, 6}, b{3, 4, 5, 6, 7, 8};
    std::printf("\n| Slots k | Estimate for A = {1..6}, B = {3..8} |\n|---:|---:|\n");
    for (int k : {4, 16, 64, 256, 4096}) std::printf("| %d | %.3f |\n", k, similarity(signature(a, k, 1), signature(b, k, 1)));
}
