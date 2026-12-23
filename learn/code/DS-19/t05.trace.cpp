#include <iostream>
#include <string>
#include <utility>
#include "leftist.hpp"

static std::string show(const Leftist& h, int k) {
    if (!k) return ".";
    const auto& d = h.t[std::size_t(k)];
    std::string s = std::to_string(d.key);
    if (d.left || d.right) s += "(" + show(h, d.left) + " " + show(h, d.right) + ")";
    return s;
}
static int merge(Leftist& h, int a, int b) {
    std::cout << "| " << show(h, a) << " | " << show(h, b) << " | ";
    if (!a || !b) {
        std::cout << "one side is empty, return the other |\n";
        return a ? a : b;
    }
    if (h.t[std::size_t(b)].key < h.t[std::size_t(a)].key) std::swap(a, b);
    std::cout << h.t[std::size_t(a)].key << " wins, its right side meets the loser |\n";
    const int m = merge(h, h.t[std::size_t(a)].right, b);
    auto& d = h.t[std::size_t(a)];
    d.right = m;
    if (h.t[std::size_t(d.left)].npl < h.t[std::size_t(d.right)].npl) std::swap(d.left, d.right);
    d.npl = h.t[std::size_t(d.right)].npl + 1;
    return a;
}
int main() {
    Leftist h;
    int a = 0, b = 0;
    for (int x : {2, 9, 6}) { const int k = h.make(x); a = h.merge(a, k); }
    for (int x : {4, 8}) { const int k = h.make(x); b = h.merge(b, k); }
    std::cout << "| first heap | second heap | what happens |\n|---|---|---|\n";
    const int r = merge(h, a, b);
    std::cout << "| result | | " << show(h, r) << " |\n";
}
