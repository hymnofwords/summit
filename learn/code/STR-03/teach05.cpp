#include <iostream>
#include "str3.hpp"

int main() {
    auto go = build_automaton("aba");
    Block a = one_letter(go, 'a'), b = one_letter(go, 'b');
    Block piece = join(join(a, b), a);                       // "aba"
    Block twice = join(piece, piece);                        // "abaaba"
    for (const Block& x : {piece, twice}) {
        for (std::size_t q = 0; q < x.to.size(); ++q)
            std::cout << q << "->" << x.to[q] << "(" << x.hits[q] << ") ";
        std::cout << "\n";
    }
}
