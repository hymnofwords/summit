#include <cstdio>
#include <string>
#include "splay.hpp"
// Splays the smallest key of a left chain, one step at a time, and compares with plain rotate-to-root.
static std::string shape(const SplaySet& s, int x) {
    if (!x) return ".";
    std::string k = std::to_string(s.t[x].key);
    if (!s.t[x].child[0] && !s.t[x].child[1]) return k;
    return k + "(" + shape(s, s.t[x].child[0]) + " " + shape(s, s.t[x].child[1]) + ")";
}
static int height(const SplaySet& s, int x) {
    return x ? 1 + std::max(height(s, s.t[x].child[0]), height(s, s.t[x].child[1])) : 0;
}
int main() {
    SplaySet a;
    for (int k = 1; k <= 7; ++k) a.insert(k);
    SplaySet b = a;
    std::printf("Start: `%s`, height %d.\n\n", shape(a, a.root).c_str(), height(a, a.root));
    std::printf("| Step | Case | Tree after the step | Height |\n|---:|---|---|---:|\n");
    int x = 1, step = 0;                         // node 1 holds key 1
    while (a.t[x].parent) {
        int p = a.t[x].parent;
        const char* name = "zig";
        if (!a.t[p].parent) a.rotate(x);
        else {
            bool same = a.side(x) == a.side(p);
            name = same ? "zig-zig" : "zig-zag";
            a.rotate(same ? p : x);
            a.rotate(x);
        }
        int top = x;
        while (a.t[top].parent) top = a.t[top].parent;
        a.root = top;
        std::printf("| %d | %s | `%s` | %d |\n", ++step, name, shape(a, top).c_str(), height(a, top));
    }
    while (b.t[x].parent) b.rotate(x);
    b.root = x;
    std::printf("\nRotating 1 upwards one level at a time instead gives `%s`, height %d.\n",
                shape(b, b.root).c_str(), height(b, b.root));
}
