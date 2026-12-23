#include <cstdio>
#include "merge.hpp"
int main() {
    ColourForest f(8);
    int a = 0, b = 0;
    std::printf("| Step | Nodes used | Shared positions met | Commonest colour | Its count | Kinds |\n|---|---:|---:|---:|---:|---:|\n");
    auto row = [&](const char* what, int k) {
        std::printf("| %s | %zu | %lld | %d | %d | %d |\n", what, f.t.size() - 1, f.overlaps, f.t[k].colour, f.t[k].best, f.t[k].kinds);
    };
    a = f.merge(a, f.single(1));
    a = f.merge(a, f.single(6));
    row("tree A = {1, 6}", a);
    b = f.merge(b, f.single(6));
    b = f.merge(b, f.single(7));
    row("tree B = {6, 7}", b);
    a = f.merge(a, b);
    row("A = merge(A, B)", a);
}
