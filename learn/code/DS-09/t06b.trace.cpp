#include "trace.hpp"
#include "squares.hpp"
int main() {
    std::vector<SquaresPolicy::S> leaves;
    for (long long x : office) leaves.push_back(SquaresPolicy::leaf(x));
    LazyTree<SquaresPolicy> t(leaves);
    std::cout << "| Operation | sum of [2, 6] | sum of squares |\n|---|---|---|\n";
    auto row = [&](const char* what) {
        auto s = t.prod(2, 6);
        std::cout << "| " << what << " | " << s.sum << " | " << s.squares << " |\n";
    };
    row("start");
    t.apply(2, 6, 5); row("add 5 to [2, 6]");
    t.apply(0, 7, -3); row("add -3 to everyone");
}
