#include <cstdio>
#include "letters.hpp"
int main() {
    std::array<int, 3> left{1, 2, 4};
    int last = 3;
    std::string word;
    std::printf("| Position | Tried | Left afterwards (a, b, c) | Can the rest be written? | Word so far |\n|---:|---|---|---|---|\n");
    for (int i = 0; i < 7; ++i)
        for (int k = 0; k < 3; ++k) {
            if (k == last || left[k] == 0) continue;
            auto after = left;
            --after[k];
            bool ok = fits(after, k);
            if (ok) { left = after; word += static_cast<char>('a' + k); last = k; }
            std::printf("| %d | %c | %d, %d, %d | %s | %s |\n", i + 1, 'a' + k, after[0], after[1], after[2],
                        ok ? "yes" : "no", word.empty() ? "(empty)" : word.c_str());
            if (ok) break;
        }
    std::printf("\n`first_word` returns %s.\n", first_word({1, 2, 4}).c_str());
}
