#include <iostream>
#include <string>
#include "affine.hpp"

static void row(const AffineTree& t, const std::string& what) {
    std::cout << "| " << what;
    for (int k : {1, 2, 3}) {
        const Node& d = t.t[std::size_t(k)];
        std::cout << " | " << d.sum << ", " << d.sq << " | ";
        if (d.tag.a == 1 && d.tag.b == 0) std::cout << "none";
        else std::cout << "x -> " << d.tag.a << "x+" << d.tag.b;
    }
    std::cout << " |\n";
}
int main() {
    AffineTree t({2, 5, 1, 4});
    std::cout << "| Step | root sum, squares | root memo | left half sum, squares | left memo | right half sum, squares | right memo |\n";
    std::cout << "|---|---|---|---|---|---|---|\n";
    row(t, "start");
    t.update(0, 1, {3, 1});
    row(t, "x -> 3x+1 on 0..1");
    t.update(0, 3, {2, 0});
    row(t, "x -> 2x on 0..3");
    t.update(0, 3, {1, 10});
    row(t, "x -> x+10 on 0..3");
    const Node d = t.query(1, 2);
    row(t, "ask 1..2 (got " + std::to_string(d.sum) + ", " + std::to_string(d.sq) + ")");
}
