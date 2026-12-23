#include <cstdio>
#include <vector>
#include "plazy.hpp"
int main() {
    std::vector<long long> a{5, 2, 8, 1};
    PersistAdd t(a);
    int v0 = t.build(0, 3, a);
    std::printf("| Step | New nodes | Version 0 sum [0,3] | New version sum [0,3] | New version sum [1,1] | Root tag |\n|---|---:|---:|---:|---:|---:|\n");
    std::printf("| build | %zu | %lld | - | - | - |\n", t.t.size() - 1, t.sum(v0, 0, 3));
    size_t before = t.t.size();
    int v1 = t.add(v0, 0, 3, 10);
    std::printf("| v1: +10 on [0,3] from v0 | %zu | %lld | %lld | %lld | %lld |\n", t.t.size() - before, t.sum(v0, 0, 3), t.sum(v1, 0, 3), t.sum(v1, 1, 1), t.t[v1].add);
    before = t.t.size();
    int v2 = t.add(v1, 1, 2, -3);
    std::printf("| v2: -3 on [1,2] from v1 | %zu | %lld | %lld | %lld | %lld |\n", t.t.size() - before, t.sum(v0, 0, 3), t.sum(v2, 0, 3), t.sum(v2, 1, 1), t.t[v2].add);
}
