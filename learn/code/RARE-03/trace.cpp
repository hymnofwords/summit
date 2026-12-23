#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::vector<std::string> rows;
#define ON_STEP(s, t, f)                                                                  \
    do {                                                                                  \
        std::ostringstream row;                                                           \
        row << "| " << s << " | " << t << " | " << f << " | ";                            \
        for (int v = 0; v < n; ++v)                                                       \
            if (net.level[v] >= 0) row << v << ' ';                                       \
        row << "| ";                                                                      \
        for (int v = 1; v <= s; ++v) row << v << "–" << p[v] << " (" << tree.value[v] << ") "; \
        row << "| ";                                                                      \
        for (int v = s + 1; v < n; ++v) row << v << "→" << p[v] << ' ';                   \
        rows.push_back(row.str() + (s + 1 == n ? "none |" : "|"));                        \
    } while (false)
#include "equivalent.hpp"
#include "read.hpp"

int main() {
    Input in = read_network();
    CutTree tree = gomory_hu(in.n, in.edges);
    std::cout << "| Flow from s | to its parent t | Value | Source side | Tree edges so far | Still waiting (vertex → group) |\n"
                 "|---|---|---|---|---|---|\n";
    for (const std::string& r : rows) std::cout << r << '\n';
}
