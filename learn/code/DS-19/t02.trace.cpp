#include <iostream>
#include <string>
#include "modtree.hpp"

static void row(ModTree& t, const std::string& what, long long before) {
    std::cout << "| " << what << " | ";
    for (int i = 0; i < 4; ++i) std::cout << t.query(i, i) << (i < 3 ? " " : "");
    std::cout << " | " << t.sum[1] << " | " << t.top[1] << " | " << t.visits - before << " |\n";
}
int main() {
    ModTree t({30, 7, 12, 5});
    std::cout << "| Step | values | sum | largest | nodes entered |\n|---|---|---|---|---|\n";
    row(t, "start", 0);
    long long at = t.visits;
    t.mod(0, 3, 10);
    row(t, "all %= 10", at);
    at = t.visits;
    t.mod(0, 3, 10);
    row(t, "all %= 10 again", at);
    at = t.visits;
    t.mod(0, 3, 6);
    row(t, "all %= 6", at);
}
