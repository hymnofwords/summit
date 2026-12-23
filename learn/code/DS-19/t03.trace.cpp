#include <iostream>
#include <string>
#include "seq.hpp"

static void walk(Seq& s, int k, std::string& out) {
    if (!k) return;
    s.push(k);
    walk(s, s.t[std::size_t(k)].left, out);
    const Fn f = s.t[std::size_t(k)].self;
    const std::string name = f.a == 2 ? "D" : (f.b == 3 ? "A3" : "A1");
    out += (out.empty() ? "" : " ") + name;
    walk(s, s.t[std::size_t(k)].right, out);
}
static void row(Seq& s, const std::string& what) {
    const Fn all = s.t[std::size_t(s.root)].fwd, back = s.t[std::size_t(s.root)].bwd;
    std::string order;
    walk(s, s.root, order);
    std::cout << "| " << what << " | " << order << " | " << all(5) << " | " << back(5) << " |\n";
}
int main() {
    Seq s;
    s.append({1, 3});                                // A3: add 3
    s.append({2, 0});                                // D: double
    s.append({1, 1});                                // A1: add 1
    std::cout << "| Step | order of booths | send 5 through, left to right | right to left |\n|---|---|---|---|\n";
    row(s, "start");
    s.reverse(0, 2);
    row(s, "reverse all");
    s.reverse(0, 1);
    row(s, "reverse positions 0..1");
    s.move(0, 0, 2);
    row(s, "move position 0 to the end");
}
