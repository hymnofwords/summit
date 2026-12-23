#include <bits/stdc++.h>
using namespace std;
// Two colours by breadth-first search on two small graphs that differ by one road.
void run(const char* title, vector<pair<int, int>> roads) {
    int n = 5; vector<vector<int>> adj(n + 1);
    for (auto [x, y] : roads) { adj[x].push_back(y); adj[y].push_back(x); }
    for (auto& l : adj) sort(l.begin(), l.end());
    vector<int> col(n + 1, -1), q = {1}; col[1] = 0; bool ok = true;
    printf("**%s**\n\n| take from queue | looks at | result |\n|:---:|:---:|:---|\n", title);
    for (size_t head = 0; head < q.size() && ok; ++head) {
        int v = q[head];
        for (int w : adj[v]) {
            if (col[w] == -1) { col[w] = col[v] ^ 1; q.push_back(w); printf("| %d | %d | new: gets colour %s |\n", v, w, col[w] ? "B" : "A"); }
            else if (col[w] == col[v]) { printf("| %d | %d | both have colour %s: clash, stop |\n", v, w, col[w] ? "B" : "A"); ok = false; break; }
            else printf("| %d | %d | already %s while %d has %s: fine |\n", v, w, col[w] ? "B" : "A", v, col[v] ? "B" : "A");
        }
    }
    printf("\n%s\n\n", ok ? "No clash: colours A and B split the nodes into two sides." : "A clash proves an odd cycle. Here it is the triangle 1 - 2 - 4 - 1: three roads, so the colours cannot alternate.");
}
int main() {
    printf("five nodes; graph 1 has the roads 1-2, 2-3, 3-4, 4-1, 1-5; graph 2 has one more road, 2-4\n\n");
    run("Graph 1", {{1, 2}, {2, 3}, {3, 4}, {4, 1}, {1, 5}});
    run("Graph 2", {{1, 2}, {2, 3}, {3, 4}, {4, 1}, {1, 5}, {2, 4}});
}
