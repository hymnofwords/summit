#include <algorithm>
#include "show.hpp"
// Newton's passes for 1/(1 - x - x^2).
int main() {
    Poly a{1, MOD - 1, MOD - 1};
    Poly b{inverse(a[0])};
    std::printf("| Pass | Trusted terms before | a times b (cut) | 2 - a b | New b |\n|---:|---:|---|---|---|\n");
    int pass = 1;
    for (int len = 1; len < 8; len *= 2, ++pass) {
        int next = 2 * len;
        Poly head(a.begin(), a.begin() + std::min<int>(next, 3));
        Poly ab = cut(multiply(head, b), next), t = ab;
        for (int& x : t) x = sub(0, x);
        t[0] = add(t[0], 2);
        std::string abText = row(ab);
        b = cut(multiply(b, t), next);
        std::printf("| %d | %d | %s | %s | %s |\n", pass, len, abText.c_str(), row(t).c_str(), row(b).c_str());
    }
}
