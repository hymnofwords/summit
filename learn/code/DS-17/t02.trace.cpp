#include <cstdio>
#include "sparse.hpp"
int main() {
    SparseSum t(16);
    std::printf("| Operation | Nodes before | Nodes after | Total of [0,15] | First position reaching 4 |\n|---|---:|---:|---:|---:|\n");
    int ops[4][2] = {{3, 2}, {12, 5}, {2, 1}, {3, 1}};
    for (auto& op : ops) {
        size_t before = t.t.size() - 1;
        t.add(op[0], op[1]);
        std::printf("| add %d at %d | %zu | %zu | %lld | %lld |\n", op[1], op[0], before, t.t.size() - 1, t.sum(0, 15), t.first(4));
    }
}
