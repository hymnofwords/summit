#include <bits/stdc++.h>
using namespace std;
// The cable that closes a loop: cables 1-2, 2-3, 2-4, 4-5, 6-7 are laid, and then the cable 5-3 arrives.
int main() {
    int n = 7;
    vector<vector<int>> adj(n + 1);
    int laid[5][2] = {{1, 2}, {2, 3}, {2, 4}, {4, 5}, {6, 7}};
    for (auto& x : laid) { adj[x[0]].push_back(x[1]); adj[x[1]].push_back(x[0]); }
    int a = 5, b = 3;
    vector<int> par(n + 1, 0), q = {a};
    par[a] = a;
    printf("Cables laid so far: 1-2, 2-3, 2-4, 4-5, 6-7. The next cable joins rooms 5 and 3. Search from room 5, writing down who discovered whom.\n\n| take from queue | rooms it discovers | parent array after (rooms 1 to 7, 0 = not reached) |\n|:---:|:---|:---|\n");
    for (size_t h = 0; h < q.size(); ++h) {
        string found;
        for (int w : adj[q[h]]) if (!par[w]) { par[w] = q[h]; q.push_back(w); found += (found.empty() ? "" : ", ") + to_string(w); }
        string ps; for (int v = 1; v <= n; ++v) ps += (v > 1 ? " " : "") + to_string(par[v]);
        printf("| %d | %s | %s |\n", q[h], found.empty() ? "none" : found.c_str(), ps.c_str());
    }
    vector<int> path;
    for (int v = b; v != a; v = par[v]) path.push_back(v);
    path.push_back(a);
    printf("\nRoom 3 was reached, so rooms 5 and 3 were already connected and the new cable closes a loop. Walking back from room 3 through the parents gives: ");
    for (size_t i = 0; i < path.size(); ++i) printf("%d%s", path[i], i + 1 < path.size() ? ", " : "");
    reverse(path.begin(), path.end());
    printf(". Turned round, the route is: ");
    for (size_t i = 0; i < path.size(); ++i) printf("%d%s", path[i], i + 1 < path.size() ? ", " : "");
    printf(". The new cable 5-3 joins its last room back to its first, so the loop has %d rooms. Room 1 hangs off the loop, and rooms 6 and 7 are in a separate piece, so none of them is on the loop.\n", (int)path.size());
}
