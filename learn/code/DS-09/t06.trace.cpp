#include "trace.hpp"
#include "generic.hpp"
struct Wrong : AssignAddPolicy {
    static F composition(F newer, F older) { return AssignAddPolicy::composition(older, newer); }  // arguments swapped
};
template <class P> static void run(const char* name) {
    std::vector<typename P::S> leaves;
    for (long long x : office) leaves.push_back(P::leaf(x));
    LazyTree<P> t(leaves);
    t.apply(0, 7, {false, 0, 1});   // add 1 to everyone
    t.apply(0, 7, {true, 10, 0});   // then set everyone to 10
    auto one = t.prod(3, 3);
    auto all = t.prod(0, 7);
    std::cout << "| " << name << " | " << one.sum << " | " << all.sum << " | " << all.low << " |\n";
}
int main() {
    std::cout << "| Composition | Element 3 | Sum of everyone | Minimum |\n|---|---|---|---|\n";
    run<AssignAddPolicy>("newer after older (right)");
    run<Wrong>("arguments swapped (wrong)");
}
