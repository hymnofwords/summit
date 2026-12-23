#pragma once
#include <algorithm>
#include <climits>
#include <map>
#include <utility>
#include <vector>
#include "lct.hpp"

// [region input]
struct Op { char type; int u, v; };       // '+' add, '-' remove, '?' ask

// For every '+', the time of the '-' that removes that copy (the number of operations if none).
inline std::vector<int> death_times(const std::vector<Op>& ops) {
    int q = static_cast<int>(ops.size());
    std::vector<int> death(q, q);
    std::map<std::pair<int, int>, std::vector<int>> open;
    for (int i = 0; i < q; ++i) {
        auto [type, u, v] = ops[i];
        if (type == '?') continue;
        std::vector<int>& stack = open[std::minmax(u, v)];
        if (type == '+') stack.push_back(i);
        else if (!stack.empty()) {
            death[stack.back()] = i;
            stack.pop_back();
        }
    }
    return death;
}
// [endregion]

// [region solve]
struct Answer { int groups; bool joined; };

// Keeps the spanning forest whose edges live longest. Vertices 1..n, edge added at time i = node n+1+i.
inline std::vector<Answer> offline_connectivity(int n, const std::vector<Op>& ops) {
    int q = static_cast<int>(ops.size()), groups = n;
    std::vector<int> death = death_times(ops);
    std::vector<int> born(q, -1);                  // born[d] = the add that dies at time d
    for (int i = 0; i < q; ++i)
        if (ops[i].type == '+' && death[i] < q) born[death[i]] = i;
    LinkCut f(n + q);
    std::vector<char> used(q, 0);                  // is add i in the forest now?
    std::vector<Answer> answers;
    auto attach = [&](int i) {
        int node = n + 1 + i;
        f.set_value(node, -death[i]);              // largest value = dies first
        f.link(node, ops[i].u);
        f.link(node, ops[i].v);
        used[i] = 1;
    };
    auto detach = [&](int i) {
        f.cut(n + 1 + i, ops[i].u);
        f.cut(n + 1 + i, ops[i].v);
        used[i] = 0;
    };
    for (int i = 0; i < q; ++i) {
        auto [type, u, v] = ops[i];
        if (type == '+' && u != v) {               // a loop never joins anything
            int top = f.path(u, v);
            if (!top) {
                attach(i);
                --groups;
            } else {
                int weakest = f.t[top].best - n - 1;
                if (death[weakest] < death[i]) {
                    detach(weakest);
                    attach(i);
                }
            }
        } else if (type == '-') {
            int j = born[i];
            if (j >= 0 && used[j]) {               // nothing alive can replace it
                detach(j);
                ++groups;
            }
        } else if (type == '?') {
            answers.push_back({groups, f.connected(u, v)});
        }
    }
    return answers;
}
// [endregion]
