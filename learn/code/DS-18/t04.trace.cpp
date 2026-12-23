#include <cstdio>
#include <string>
#include "offline.hpp"
// Runs the solver on growing prefixes of one script, so each row shows the real state.
int main() {
    std::vector<Op> ops{{'+', 1, 2}, {'+', 2, 3}, {'+', 1, 3}, {'?', 1, 3}, {'-', 1, 2},
                        {'?', 1, 2}, {'-', 2, 3}, {'?', 1, 2}};
    std::vector<int> death = death_times(ops);
    std::printf("| Time | Operation | Removed at | Groups afterwards |\n|---:|---|---|---:|\n");
    int q = static_cast<int>(ops.size());
    for (int i = 0; i < q; ++i) {
        std::vector<Op> prefix(ops.begin(), ops.end());
        prefix.insert(prefix.begin() + i + 1, Op{'?', 1, 1});
        std::vector<Answer> all = offline_connectivity(3, prefix);
        int asked = 0;
        for (int j = 0; j < i + 1; ++j) asked += ops[j].type == '?';
        std::string when = ops[i].type != '+' ? "" : death[i] == q ? "never" : "time " + std::to_string(death[i]);
        std::printf("| %d | `%c %d %d` | %s | %d |\n", i, ops[i].type, ops[i].u, ops[i].v, when.c_str(),
                    all[asked].groups);
    }
}
