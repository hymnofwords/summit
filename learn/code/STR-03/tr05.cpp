#include <iostream>
#include <string>
#include "str3.hpp"
int main() {
    auto go = build_automaton("aba");
    Block a = one_letter(go, 'a'), b = one_letter(go, 'b');
    Block ab = join(a, b), aba = join(ab, a), six = join(aba, aba);
    std::cout << "| Start state | Block a | Block b | Block ab | Block aba | Block abaaba |\n|---|---|---|---|---|---|\n";
    for (int q = 0; q <= 3; ++q) {
        std::cout << "| " << q;
        for (const Block* x : {&a, &b, &ab, &aba, &six}) std::cout << " | ends " << x->to[q] << ", hits " << x->hits[q];
        std::cout << " |\n";
    }
}
