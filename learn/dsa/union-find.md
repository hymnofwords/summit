# Union-Find
icon: union
tier: 3
order: 8
needs: dfs-ii
line: Merge groups again and again, and always know who belongs together.
---
Union-find keeps track of groups that grow together over time. It answers one question very quickly: are these two in the same group? Each element points to a parent, and the one at the top of such a chain is the representative of the group. To merge two groups, hang one representative below the other.

| What you store | C++ | Python | Java |
| --- | --- | --- | --- |
| Parent of each element | `vector<int>` | `list` | `int[]` |
| Size of each group | `vector<int>` | `list` | `int[]` |
| Number of groups | `int` | `int` | `int` |

No standard library contains it, but it takes only about ten lines. Do not leave out the two improvements. Without them a bad order of merges builds one long chain, and every question takes $O(n)$.

- **Path compression:** on the way up, make each element point higher, closer to the top.
- **Union by size:** hang the smaller group below the larger one.

With both, each operation takes almost constant time. The exact bound is $O(\alpha(n))$, and $\alpha(n)$ stays below 5 for every number you will ever meet.

| Operation | Simple chains | With both improvements |
| --- | --- | --- |
| Find the representative | $O(n)$ | $O(\alpha(n))$ |
| Merge two groups | $O(n)$ | $O(\alpha(n))$ |
| Same group? | $O(n)$ | $O(\alpha(n))$ |

Groups can only be merged, never divided. If edges are **removed** in a task, work through the events backwards, so that removing becomes adding.

Use it when connections arrive one by one and you want to know how many groups there are, whether two things are connected, or what a whole group adds up to.

First you count groups. Then you ask about one group and add something up for every group. The last problem is Kruskal's algorithm for the cheapest network.

=== min-new-edges-to-connect | silver | core
An undirected graph has `n` nodes with the numbers 1 to `n`. `edges` lists its connections. Some may appear twice, and some may lead from a node to itself. You may add connections between any nodes. Return the smallest number of new connections after which every node can reach every other.
@sig int linksNeeded(int n, vector<vector<int>>& edges)
@ex n = 5, edges = [[1,2],[3,4],[4,3],[5,5]] => 2 :: The groups are 1 2, then 3 4, then 5.
@ex n = 3, edges = [] => 2
@lim
- `n` is between 1 and 100,000, with up to 200,000 connections
@lesson
## Idea

At the start every node is a group of its own. Go through the connections. If the two ends belong to different groups, merge them, and there is one group fewer. At the end each new connection can join two groups, so you need one fewer than there are groups.

```cpp
int find(vector<int>& parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int linksNeeded(int n, vector<vector<int>>& edges) {
    vector<int> parent(n + 1), size(n + 1, 1);
    iota(parent.begin(), parent.end(), 0);
    int groups = n;
    for (auto& e : edges) {
        int a = find(parent, e[0]), b = find(parent, e[1]);
        if (a == b) continue;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        groups--;
    }
    return groups - 1;
}
```

Almost linear: $O((n + m) \cdot \alpha(n))$.

## The line in `find`

`parent[x] = parent[parent[x]]` lets every second node on the way skip one step. So the chain gets half as long with each visit. That does almost as much as pointing everybody directly at the top, and it needs no second loop.

## Why groups minus 1

One new connection can reduce the number of groups by 1 at most. So you cannot do with fewer. And joining the groups in a row needs exactly that many.

## Good to know

Double connections and loops need no special case: both ends then have the same representative. A search with [[largest-connected-region]] in mind works too. Union-find saves you the lists of neighbours and can go on when new edges arrive.

## Try next

After each connection, return the size of the largest group.

=== minimum-reachable-edge-weight | silver
An undirected graph has `n` nodes with the numbers 1 to `n`. An edge `[a, b, w]` connects `a` and `b` and has the weight `w`. You walk from node 1 to node `n` and may use nodes and edges as often as you like. The value of a walk is the smallest weight among its edges. Return the smallest value a walk can have. There is always a way from 1 to `n`.
@sig int lightestOnWalk(int n, vector<vector<int>>& edges)
@ex n = 4, edges = [[1,4,8],[1,2,3],[4,3,5]] => 3 :: Go to 2, come back, and then go to 4.
@ex n = 5, edges = [[1,5,7],[2,3,1]] => 7 :: The light edge cannot be reached.
@lim
- `n` is between 2 and 100,000, with 1 to 100,000 edges
- Weights are between 1 and 10,000
@lesson
## Idea

You may take detours without limit. So you can visit **any** edge in the group of node 1, turn round and still go to `n`. The question is therefore: what is the lightest edge in the group of node 1?

```cpp
int find(vector<int>& parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int lightestOnWalk(int n, vector<vector<int>>& edges) {
    vector<int> parent(n + 1), size(n + 1, 1);
    iota(parent.begin(), parent.end(), 0);
    for (auto& e : edges) {
        int a = find(parent, e[0]), b = find(parent, e[1]);
        if (a == b) continue;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
    }
    int best = INT_MAX, home = find(parent, 1);
    for (auto& e : edges)
        if (find(parent, e[0]) == home) best = min(best, e[2]);
    return best;
}
```

Two passes over the edges, almost linear.

## Look through the disguise

The text sounds like a shortest path, but it is not one. Because everything may be used again, the walk itself does not matter, only who is connected. Always check whether a rule like "as often as you like" makes the order meaningless.

## Why two passes

While you are still merging, you do not know yet whether an edge will belong to the group of node 1. So first merge everything, then look.

Testing one end of each edge is enough, because both ends are always in the same group.

## Try next

Now you may use each edge only once. Why is the problem much harder then?

=== minimum-recolor-cost-for-pairs | silver
There are `n` objects with the numbers 0 to `n - 1`. `colors[i]` is the color of object `i`. Repainting any object in color `u` costs `costs[u]`. For every pair `[a, b]` in `pairs`, objects `a` and `b` must have the same color at the end. Return the lowest total cost.
@sig long long paintCost(vector<int>& colors, vector<int>& costs, vector<vector<int>>& pairs)
@ex colors = [2,0,0], costs = [5,4,9], pairs = [[0,1],[1,2]] => 5 :: Repaint object 0 in color 0.
@ex colors = [0,1], costs = [10,9,2], pairs = [[0,1]] => 4 :: Painting both in color 2 is cheapest.
@lim
- 2 to 200,000 objects and 0 to 200,000 pairs
- 1 to 50 colors with costs from 1 to 1,000,000,000
@lesson
## Idea

"The same color" is passed on: if `a` must match `b` and `b` must match `c`, all three must be equal. So the pairs form groups, and each group needs one common color. The groups do not influence each other. For each one try every color:

$$\text{cost}(u) = (\text{size} - \text{how many already have } u) \cdot \text{costs}[u]$$

```cpp
int find(vector<int>& parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

long long paintCost(vector<int>& colors, vector<int>& costs, vector<vector<int>>& pairs) {
    int n = colors.size(), k = costs.size();
    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);
    vector<vector<int>> group(n);
    for (int i = 0; i < n; i++) group[i] = {i};
    for (auto& p : pairs) {
        int a = find(parent, p[0]), b = find(parent, p[1]);
        if (a == b) continue;
        if (group[a].size() < group[b].size()) swap(a, b);
        parent[b] = a;
        group[a].insert(group[a].end(), group[b].begin(), group[b].end());
        group[b].clear();
    }
    long long total = 0;
    for (auto& g : group) {
        if (g.size() < 2) continue;                // nothing to match
        vector<long long> have(k, 0);
        for (int i : g) have[colors[i]]++;
        long long best = LLONG_MAX;
        for (int u = 0; u < k; u++) best = min(best, ((long long)g.size() - have[u]) * costs[u]);
        total += best;
    }
    return total;
}
```

With `k` colors this is about $O(n \log n + nk)$.

## Why the members may be moved around

Each merge copies the smaller group into the larger one. A member that is copied afterwards lives in a group at least twice as large. That can happen to it only $\log_2 n$ times. This "small to large" rule is worth knowing on its own.

## Mistakes to avoid

- The best color may be one that nobody in the group has. The second example shows it.
- The total can reach 200 trillion.

## Try next

Now a pair may also say "these two must be **different**", and there are only two colors. See [[count-two-color-assignments]].

=== minimum-cost-to-connect-all-nodes | silver | core
There are `n` places with the numbers 1 to `n`. An entry `[a, b, c]` says that a line between `a` and `b` can be built for the price `c`. Choose lines so that every place is connected with every other, directly or over other places, as cheaply as possible. Return the total price, or -1 if it is impossible.
@sig long long networkPrice(int n, vector<vector<int>>& edges)
@ex n = 4, edges = [[1,2,4],[2,3,1],[1,3,2],[3,4,7]] => 10 :: The lines for 1, 2 and 7.
@ex n = 3, edges = [[1,2,5]] => -1
@ex n = 1, edges = [] => 0
@lim
- `n` is between 1 and 100,000, with up to 200,000 possible lines
- Prices are between 1 and 1,000,000,000
@lesson
## Idea

This is the **minimum spanning tree**, and Kruskal's algorithm finds it. Sort the lines by price. Take each one, unless its two ends are already connected. Union-find answers that question.

```cpp
int find(vector<int>& parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

long long networkPrice(int n, vector<vector<int>>& edges) {
    sort(edges.begin(), edges.end(), [](auto& x, auto& y) { return x[2] < y[2]; });
    vector<int> parent(n + 1), size(n + 1, 1);
    iota(parent.begin(), parent.end(), 0);
    long long total = 0;
    int built = 0;
    for (auto& e : edges) {
        int a = find(parent, e[0]), b = find(parent, e[1]);
        if (a == b) continue;                      // would only close a circle
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        total += e[2];
        built++;
    }
    return built == n - 1 ? total : -1;
}
```

The sorting decides the time: $O(m \log m)$.

## Why the cheapest first is right

Suppose we take a line `e`, but some best network does not contain it. Add `e` to that network, and a circle appears. On this circle there is another line that also connects the group on one side of `e` with the rest. We had not taken it before `e`, so it costs at least as much. Exchange it for `e`. The network is still connected and not more expensive. So `e` was a good choice.

## How you know that everything is connected

Each line you take reduces the number of groups by one. From `n` groups to one group takes exactly `n - 1` lines. If you have fewer at the end, some places cannot be reached.

## Looking back at this topic

| Problem | What union-find is used for |
| --- | --- |
| [[min-new-edges-to-connect]] | count groups |
| [[minimum-reachable-edge-weight]] | ask about one group |
| [[minimum-recolor-cost-for-pairs]] | collect the members of every group |
| this one | avoid circles |

The other well-known method is Prim's. It lets one network grow and always adds the cheapest line that leads out of it, with a heap.

## Try next

Lines that already exist cost nothing. What do you change at the start?
