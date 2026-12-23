#include <iostream>
#include <string>
#include "str3.hpp"

// w0 = first letter; w(i) = w(i-1) + letter i + w(i-1). Count p inside the last word.
int main() {
    std::string p, letters;
    std::cin >> p >> letters;                        // at most 60 letters, so counts fit in 64 bits
    auto go = build_automaton(p);
    Block word = one_letter(go, letters[0]);
    for (std::size_t i = 1; i < letters.size(); ++i)
        word = join(join(word, one_letter(go, letters[i])), word);
    std::cout << word.hits[0] << "\n";
}
