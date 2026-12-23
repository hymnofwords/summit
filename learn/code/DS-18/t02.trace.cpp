#include <cstdio>
#include <string>
#include "lct.hpp"
// Shows the preferred paths (one splay tree each) after each operation.
static void in_order(LinkCut& f, int x, std::string& out) {
    if (!x) return;
    f.push(x);
    in_order(f, f.t[x].child[0], out);
    out += (out.empty() ? "" : " ") + std::to_string(x);
    in_order(f, f.t[x].child[1], out);
}
static std::string paths(LinkCut& f, int n) {
    std::string all;
    for (int x = 1; x <= n; ++x) {
        if (!f.is_top(x)) continue;
        std::string one;
        in_order(f, x, one);
        all += "[" + one + "]";
        // the path hangs from the splay root's parent pointer
        if (f.t[x].parent) all += " under " + std::to_string(f.t[x].parent);
        all += ", ";
    }
    all.resize(all.size() - 2);
    return all;
}
int main() {
    LinkCut f(6);
    f.link(2, 1);
    f.link(3, 1);
    f.link(4, 2);
    f.link(5, 2);
    f.link(6, 4);
    f.make_root(1);
    std::printf("| Operation | Preferred paths, each listed from the top downwards |\n|---|---|\n");
    auto row = [&](const char* name) { std::printf("| %s | %s |\n", name, paths(f, 6).c_str()); };
    row("after building and make_root(1)");
    f.access(6); row("access(6)");
    f.access(5); row("access(5)");
    f.access(3); row("access(3)");
    f.make_root(6); row("make_root(6)");
    f.cut(2, 4); row("cut(2, 4)");
    f.link(4, 3); row("link(4, 3)");
}
