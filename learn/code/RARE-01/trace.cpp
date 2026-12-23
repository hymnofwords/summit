#include <iostream>
#include <string>
#include <vector>

struct Row { std::string step, what, queue, bases; };
std::vector<Row> rows;
template <class T> std::string join(const T& v, std::size_t from = 0) {
    std::string s;
    for (std::size_t i = from; i < v.size(); ++i) s += (s.empty() ? "" : " ") + std::to_string(v[i]);
    return s;
}
#define RECORD(k, t) rows.push_back({k, t, join(queue), join(base)})
#define ON_GROW(u, w) RECORD("grow", std::to_string(u) + " - " + std::to_string(w) + " = " + std::to_string(mate[w]))
#define ON_SHRINK(u, w, b) RECORD("shrink", "edge " + std::to_string(u) + " - " + std::to_string(w) + ", base " + std::to_string(b))
#define ON_PATH(w) RECORD("free end", std::to_string(queue[head]) + " - " + std::to_string(w))
#include "blossom.hpp"
#include "read.hpp"

int main() {
    Graph g = read_graph();
    Blossom solver(g);
    int k;
    std::cin >> k;
    for (int a, b; k--;) {
        std::cin >> a >> b;
        solver.mate[a] = b;
        solver.mate[b] = a;
    }
    int root;
    std::cin >> root;
    int end = solver.search(root);
    std::cout << "| Event | Edges used | Queue at that moment | Bases of vertices 0, 1, 2, ... before it |\n|---|---|---|---|\n";
    for (const Row& r : rows) std::cout << "| " << r.step << " | " << r.what << " | " << r.queue << " | " << r.bases << " |\n";
    if (end == -1) {
        std::cout << "\nNo augmenting path from " << root << ".\n";
        return 0;
    }
    std::vector<int> path;
    for (int w = end; w != -1;) {
        int u = solver.parent[w];
        path.push_back(w);
        path.push_back(u);
        w = solver.mate[u];
    }
    std::cout << "\nPath from the free end back to the root: " << join(path) << "\n";
}
