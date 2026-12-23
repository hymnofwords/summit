#include <cstdio>
#include <string>
#include <vector>
#include "editor.hpp"
// The stack build of "plan" with chosen tickets.
int main() {
    Editor e;
    const std::string s = "plan";
    const unsigned p[] = {40, 20, 30, 10};
    std::vector<int> spine;
    std::printf("| Letter | Ticket | Popped (become the left child) | Hangs under | Stack afterwards |\n|---|---:|---|---|---|\n");
    for (int i = 0; i < 4; ++i) {
        int v = e.make(s[i]), below = 0;
        e.t[v].pri = p[i];
        std::string popped;
        while (!spine.empty() && e.t[spine.back()].pri > e.t[v].pri) {
            below = spine.back();
            popped += (popped.empty() ? "" : ", ") + std::string(1, e.t[below].ch);
            e.pull(below);
            spine.pop_back();
        }
        e.t[v].left = below;
        std::string under = spine.empty() ? "nothing: it is the new root" : std::string(1, e.t[spine.back()].ch) + " (right side)";
        if (!spine.empty()) e.t[spine.back()].right = v;
        spine.push_back(v);
        std::string stack;
        for (int u : spine) stack += (stack.empty() ? "" : " ") + std::string(1, e.t[u].ch);
        std::printf("| %c | %u | %s | %s | %s |\n", s[i], p[i], popped.empty() ? "none" : popped.c_str(), under.c_str(), stack.c_str());
    }
}
