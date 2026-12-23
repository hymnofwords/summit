#include <algorithm>
#include <string>
#include <utility>
#include "io.hpp"

struct LengauerTarjan {
    // Everything below except `number` and `vertex` is indexed by DFS number 1..count.
    int count = 0;
    std::vector<int> number;                  // vertex -> DFS number, 0 = not reached
    std::vector<int> vertex, parent;          // DFS number -> vertex, parent's number
    std::vector<int> semi, best, above, idom;  // best and above belong to the forest
    std::vector<std::vector<int>> into, bucket;

    // [region dfs]
    void depth_first(const std::vector<std::vector<int>>& out, int root) {
        std::vector<std::pair<int, int>> stack;  // {vertex, next edge to try}
        auto discover = [&](int v, int from) {
            number[v] = ++count;
            vertex[count] = v;
            parent[count] = from;
            semi[count] = best[count] = count;
            stack.push_back({v, 0});
        };
        discover(root, 0);
        while (!stack.empty()) {
            auto [v, next] = stack.back();
            if (next == int(out[v].size())) {
                stack.pop_back();
                continue;
            }
            ++stack.back().second;
            int to = out[v][next];
            if (number[to] == 0) discover(to, number[v]);
            into[number[to]].push_back(number[v]);  // only edges from reached vertices
        }
    }
    // [endregion]

    // [region eval]
    // Among v and its forest ancestors (forest root excluded), who has the smallest semi?
    int eval(int v) {
        if (above[v] == 0) return v;  // v is a forest root: not processed yet
        std::vector<int> path;
        for (int x = v; above[above[x]] != 0; x = above[x]) path.push_back(x);
        std::reverse(path.begin(), path.end());  // repair the highest vertex first
        for (int x : path) {
            int a = above[x];
            if (semi[best[a]] < semi[best[x]]) best[x] = best[a];
            above[x] = above[a];  // skip over a from now on
        }
        return best[v];
    }
    // [endregion]

    std::vector<int> solve(const std::vector<std::vector<int>>& out, int root) {
        int n = int(out.size());
        number.assign(n, 0);
        for (auto* a : {&vertex, &parent, &semi, &best, &above, &idom}) a->assign(n + 1, 0);
        into.assign(n + 1, {});
        bucket.assign(n + 1, {});
        depth_first(out, root);
        // [region main]
        std::cout << "| w | edges into w from | semi(w) | linked under | bucket emptied |\n|---:|---|---:|---:|---|\n";
        for (int w = count; w >= 2; --w) {
            for (int v : into[w]) semi[w] = std::min(semi[w], semi[eval(v)]);  // step 1
            bucket[semi[w]].push_back(w);  // decide idom[w] later
            int p = parent[w];
            std::string note;
            above[w] = p;  // step 2: link w into the forest
            for (int v : bucket[p]) {  // step 3: now the whole path p -> v is linked
                int u = eval(v);
                idom[v] = semi[u] < semi[v] ? u : p;
                note += (note.empty() ? "" : "; ") + std::to_string(v) + ": u=" + std::to_string(u) +
                        (semi[u] < semi[v] ? ", same as u" : ", idom " + std::to_string(p));
            }
            bucket[p].clear();
            std::string seen;
            for (int v : into[w]) seen += (seen.empty() ? "" : ", ") + std::to_string(v);
            std::cout << "| " << w << " | " << seen << " | " << semi[w] << " | " << p << " | "
                      << (note.empty() ? "nothing waiting" : note) << " |\n";
        }
        // [endregion]
        // [region finish]
        std::vector<int> answer(n, -1);
        answer[root] = root;
        for (int w = 2; w <= count; ++w) {
            if (idom[w] != semi[w]) idom[w] = idom[idom[w]];  // "same as u" resolved
            answer[vertex[w]] = vertex[idom[w]];
        }
        return answer;
        // [endregion]
    }
};

int main() {
    Input g = read_graph();
    LengauerTarjan solver;
    std::vector<int> answer = solver.solve(g.out, g.s);
    std::cout << "\n| vertex | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |\n|---|---|---|---|---|---|---|---|---|\n| semi |";
    for (int v = 0; v < g.n; ++v)
        std::cout << ' ' << (v && solver.number[v] ? std::to_string(solver.semi[solver.number[v]]) : "-") << " |";
    std::cout << "\n| final idom |";
    for (int v = 0; v < g.n; ++v) std::cout << ' ' << (v != g.s && answer[v] >= 0 ? std::to_string(answer[v] + 1) : "-") << " |";
    std::cout << '\n';
}
