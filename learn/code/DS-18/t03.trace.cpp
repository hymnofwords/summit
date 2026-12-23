#include <cstdio>
#include <string>
#include "ett.hpp"
// Prints the tour sequence of every tree after each operation.
static void in_order(EulerForest& f, int x, std::string& out) {
    if (!x) return;
    in_order(f, f.t[x].child[0], out);
    std::string name = std::to_string(x);
    if (!f.t[x].loop)
        for (auto& [key, node] : f.arc)
            if (node == x) name = std::to_string(key.first) + ">" + std::to_string(key.second);
    out += (out.empty() ? "" : " ") + name;
    in_order(f, f.t[x].child[1], out);
}
int main() {
    EulerForest f(5);
    std::printf("| Operation | Tour of each tree |\n|---|---|\n");
    auto row = [&](const char* op) {
        std::string all, done(6, 0);
        for (int v = 1; v <= 5; ++v) {
            bool seen = false;
            for (int u = 1; u < v; ++u)
                if (f.connected(u, v)) seen = true;
            if (seen) continue;
            int top = v;
            while (f.t[top].parent) top = f.t[top].parent;
            std::string one;
            in_order(f, top, one);
            all += (all.empty() ? "[" : ", [") + one + "]";
        }
        std::printf("| %s | %s |\n", op, all.c_str());
    };
    row("start");
    f.link(1, 2); row("link(1, 2)");
    f.link(1, 3); row("link(1, 3)");
    f.link(4, 5); row("link(4, 5)");
    f.link(2, 4); row("link(2, 4)");
    f.cut(1, 2); row("cut(1, 2)");
}
