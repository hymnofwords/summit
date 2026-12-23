// Snippets for TR-02 (Trees II). Every region is shown in an article; main() checks them with asserts on the nine-town example.
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <vector>
using namespace std;

// [region order]
// Lists every town after its parent (parent[1] = 0). Walking the list backwards visits children before parents.
// Tree in g (towns 1..n, adjacency lists). No recursion, so a chain of 200000 towns is safe.
vector<int> parentsFirst(int n, const vector<vector<int>>& g, vector<int>& parent) {
    parent.assign(n + 1, 0);
    vector<int> order = {1};
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : g[order[i]])
            if (v != parent[order[i]]) parent[v] = order[i], order.push_back(v);
    return order;
}
// [endregion]

// [region diam-two]
// Distances (in roads) from `from`; the last town in the queue is a farthest one.
vector<int> walkFrom(int from, const vector<vector<int>>& g, int& last) {
    vector<int> dist(g.size(), -1), q = {from};
    dist[from] = 0;
    for (size_t i = 0; i < q.size(); ++i)
        for (int v : g[q[i]])
            if (dist[v] < 0) dist[v] = dist[q[i]] + 1, q.push_back(v);
    last = q.back();
    return dist;
}
// Returns the diameter in roads; a and b become the two ends of one longest path.
int diameterTwoPasses(const vector<vector<int>>& g, int& a, int& b) {
    walkFrom(1, g, a);                                      // pass 1: the farthest town from any start is one end
    vector<int> da = walkFrom(a, g, b);                     // pass 2: the farthest town from that end is the other end
    return da[b];
}
// [endregion]

// [region diam-dp]
// Diameter by dynamic programming: height[v] = longest chain going down from v. At every town, the two best
// chains from different children join into the longest path whose highest town is v.
int diameterByHeights(int n, const vector<vector<int>>& g) {
    vector<int> parent, order = parentsFirst(n, g, parent);
    vector<int> best1(n + 1, 0), best2(n + 1, 0);           // the two longest chains (in roads) below v, through different children
    int diameter = 0;
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i];
        diameter = max(diameter, best1[v] + best2[v]);      // path with v on top
        int p = parent[v];
        if (!p) continue;
        int chain = best1[v] + 1;                           // v's best chain, extended by the road up to p
        if (chain > best1[p]) best2[p] = best1[p], best1[p] = chain;
        else if (chain > best2[p]) best2[p] = chain;
    }
    return diameter;
}
// [endregion]

// [region ecc-ends]
// Farthest distance from every town: it is the larger of the distances to the two ends of a longest path.
vector<int> farthestFromEach(int n, const vector<vector<int>>& g) {
    int a, b, ignore;
    diameterTwoPasses(g, a, b);
    vector<int> da = walkFrom(a, g, ignore), db = walkFrom(b, g, ignore), far(n + 1, 0);
    for (int v = 1; v <= n; ++v) far[v] = max(da[v], db[v]);
    return far;
}
// [endregion]

// [region ecc-updown]
// Farthest distance from every town by two sweeps over the rooted tree, with no second search.
// down1/down2 = the two longest chains going down from v through different children.
// up[v] = the longest path that starts by stepping from v to its parent.
vector<int> farthestByTwoSweeps(int n, const vector<vector<int>>& g) {
    vector<int> parent, order = parentsFirst(n, g, parent);
    vector<int> down1(n + 1, 0), down2(n + 1, 0), up(n + 1, 0), far(n + 1, 0);
    for (int i = n - 1; i > 0; --i) {                       // children before parents
        int v = order[i], p = parent[v], chain = down1[v] + 1;
        if (chain > down1[p]) down2[p] = down1[p], down1[p] = chain;
        else if (chain > down2[p]) down2[p] = chain;
    }
    far[1] = down1[1];
    for (int i = 1; i < n; ++i) {                           // parents before children
        int v = order[i], p = parent[v];
        int sibling = (down1[v] + 1 == down1[p]) ? down2[p] : down1[p];   // best chain at p that avoids v's branch
        up[v] = 1 + max(up[p], sibling);
        far[v] = max(down1[v], up[v]);
    }
    return far;
}
// [endregion]

// [region take-skip]
// Largest total value of towns with no two joined by a road.
// take = v is chosen, skip = v is not chosen; both count only the subtree of v.
long long bestIndependent(int n, const vector<long long>& value, const vector<vector<int>>& g) {
    vector<int> parent, order = parentsFirst(n, g, parent);
    vector<long long> take(value), skip(n + 1, 0);
    for (int i = n - 1; i > 0; --i) {
        int v = order[i], p = parent[v];
        take[p] += skip[v];                                 // p chosen: this child must be skipped
        skip[p] += max(take[v], skip[v]);                   // p skipped: this child may go either way
    }
    return max(take[1], skip[1]);
}
// [endregion]

// [region matching]
// Most roads with no town used twice, by a greedy walk from the bottom: a town that is still free when we
// reach it is matched with its parent if the parent is also free.
int maxMatching(int n, const vector<vector<int>>& g) {
    vector<int> parent, order = parentsFirst(n, g, parent);
    vector<bool> used(n + 1, false);
    int pairs = 0;
    for (int i = n - 1; i > 0; --i) {
        int v = order[i], p = parent[v];
        if (!used[v] && !used[p]) used[v] = used[p] = true, ++pairs;
    }
    return pairs;
}
// [endregion]

// [region pieces]
// Pairs {a, b} of different towns whose path contains v (ends included).
// Removing v leaves pieces: one per child (size[c]) and, unless v is the root, one above (n - size[v]).
long long pairsThrough(int n, int v, const vector<int>& parent, const vector<int>& size, const vector<vector<int>>& g) {
    long long squares = 0;
    for (int c : g[v]) {
        long long piece = (c == parent[v]) ? n - size[v] : size[c];
        squares += piece * piece;
    }
    long long across = ((long long)(n - 1) * (n - 1) - squares) / 2;   // pairs in different pieces
    return across + (n - 1);                                           // plus every pair that has v as an end
}
// [endregion]

// [region sizes]
// size[v] = towns in the subtree of v, depth[v] = roads from the root.
void subtreeSizes(int n, const vector<vector<int>>& g, vector<int>& parent, vector<int>& order, vector<int>& size, vector<int>& depth) {
    order = parentsFirst(n, g, parent);
    size.assign(n + 1, 1), depth.assign(n + 1, 0);
    for (int i = 1; i < n; ++i) depth[order[i]] = depth[parent[order[i]]] + 1;
    for (int i = n - 1; i > 0; --i) size[parent[order[i]]] += size[order[i]];
}
// [endregion]

// [region reroot-sum]
// total[v] = sum of the distances from v to every town, for every v, in O(n).
vector<long long> distanceSums(int n, const vector<vector<int>>& g) {
    vector<int> parent, order, size, depth;
    subtreeSizes(n, g, parent, order, size, depth);
    vector<long long> total(n + 1, 0);
    for (int v = 1; v <= n; ++v) total[1] += depth[v];
    for (int i = 1; i < n; ++i) {                           // parents come first, so total[parent] is ready
        int v = order[i];
        total[v] = total[parent[v]] + n - 2 * size[v];      // size[v] towns get nearer, the other n - size[v] further
    }
    return total;
}
// [endregion]

// [region stack-dfs]
// Depth-first walk with an explicit stack. `next[v]` remembers how far we got through g[v], like a bookmark.
// The moment recursion would return from v is the moment its bookmark reaches the end of g[v].
vector<int> finishOrder(int n, const vector<vector<int>>& g) {
    vector<int> parent(n + 1, 0), next(n + 1, 0), stack = {1}, done;
    while (!stack.empty()) {
        int v = stack.back();
        if (next[v] < (int)g[v].size()) {
            int c = g[v][next[v]++];
            if (c != parent[v]) parent[c] = v, stack.push_back(c);   // the call recursion would make
        } else {
            stack.pop_back();
            done.push_back(v);                              // the return recursion would make
        }
    }
    return done;
}
// [endregion]

int main() {
    const int n = 9;
    const int roads[8][2] = {{1, 2}, {1, 3}, {2, 4}, {2, 5}, {5, 6}, {5, 7}, {3, 8}, {8, 9}};
    vector<vector<int>> g(n + 1);
    for (auto& r : roads) g[r[0]].push_back(r[1]), g[r[1]].push_back(r[0]);
    for (int v = 1; v <= n; ++v) sort(g[v].begin(), g[v].end());

    int a, b;
    assert(diameterTwoPasses(g, a, b) == 6);
    assert(diameterByHeights(n, g) == 6);
    vector<int> far = farthestFromEach(n, g);
    assert(far[1] == 3 && far[4] == 5 && far[9] == 6 && far[5] == 5);
    assert(farthestByTwoSweeps(n, g) == far);
    unsigned long long seed = 12345;                        // small random trees: both methods must agree
    auto next = [&]() { seed = seed * 6364136223846793005ULL + 1442695040888963407ULL; return (int)(seed >> 33); };
    for (int round = 0; round < 300; ++round) {
        int m = 1 + next() % 12;
        vector<vector<int>> h(m + 1);
        for (int v = 2; v <= m; ++v) {
            int p = 1 + next() % (v - 1);
            h[v].push_back(p), h[p].push_back(v);
        }
        assert(farthestByTwoSweeps(m, h) == farthestFromEach(m, h));
    }
    vector<long long> value = {0, 5, 4, 3, 6, 2, 5, 3, 4, 6};
    assert(bestIndependent(n, value, g) == 25);
    assert(maxMatching(n, g) == 4);
    vector<int> parent, order, size, depth;
    subtreeSizes(n, g, parent, order, size, depth);
    assert(size[1] == 9 && size[2] == 5 && size[3] == 3 && depth[9] == 3);
    // town 5 sits between {6}, {7} and the rest: 9 towns, pieces 1, 1 and 6 -> pairs across = (64 - 38) / 2 = 13, plus 8
    assert(pairsThrough(n, 5, parent, size, g) == 21);
    vector<long long> total = distanceSums(n, g);
    assert(total[1] == 17 && total[2] == 16 && *min_element(total.begin() + 1, total.end()) == 16);
    vector<int> done = finishOrder(n, g);
    assert((int)done.size() == n && done.back() == 1 && done.front() == 4);
    puts("snippets ok");
}
