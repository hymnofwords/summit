# Shortest Paths
icon: compass
tier: 3
order: 11
needs: bfs-ii, heaps
line: Find the cheapest way when the edges of a graph have different costs.
---
Breadth-first search finds the way with the fewest edges. If the edges have costs, that is no longer the same as the cheapest way. Three algorithms fill this gap.

**Dijkstra** always settles the nearest node that is still open. A heap finds it. If no edge is negative, no later detour can improve a settled node, so its distance is final.

| Algorithm | Allowed costs | Good for |
| --- | --- | --- |
| Dijkstra | not negative | one start |
| Bellman-Ford | any, and it notices endless improvement | one start, negative edges |
| Floyd-Warshall | any, without negative cycles | all pairs, few nodes |

The common mistake is Dijkstra with negative edges. It does not crash, it quietly returns wrong numbers, because a settled node could still be improved. Then you need Bellman-Ford, which is slower.

On the other hand, Dijkstra does not need sums. It only needs that a way never gets cheaper by becoming longer. "The worst step on the way" also has this property.

If all edges cost the same, breadth-first search is enough. It is Dijkstra without a heap.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Dijkstra with a heap | $O((V + E) \log V)$ | $O(V + E)$ |
| Bellman-Ford | $O(VE)$ | $O(V)$ |
| Floyd-Warshall | $O(V^3)$ | $O(V^2)$ |

Use them when connections have costs and you want the cheapest way from one place, the cheapest ways between all places, or to find out whether going in circles pays off forever.

The ladder begins with plain Dijkstra. Then the largest step counts instead of the sum. After that come negative numbers with Bellman-Ford and finally all pairs with Floyd-Warshall.

=== single-source-shortest-distances | silver | core
A directed graph has `n` nodes with the numbers 1 to `n`. An edge `[a, b, c]` leads from `a` to `b` and has the length `c`. Loops and several edges between the same nodes are possible. Every node can be reached from node 1. Return the shortest distances from node 1 to the nodes 1, 2, …, `n`.
@sig vector<int> distancesFromOne(int n, vector<vector<int>>& edges)
@ex n = 4, edges = [[1,2,5],[1,3,1],[3,2,2],[2,4,1]] => [0,3,1,4] :: The way to 2 over 3 is shorter than the direct one.
@ex n = 1, edges = [[1,1,7]] => [0]
@lim
- `n` is between 1 and 100,000, with 1 to 200,000 edges
- Lengths are between 1 and 10,000
@lesson
## Idea

Keep the best known distance for each node. Take the open node with the smallest one out of a heap. It is final. Check all its edges: is the way over this node shorter than what the neighbour has so far? Then note the new distance and put the neighbour into the heap.

```cpp
vector<int> distancesFromOne(int n, vector<vector<int>>& edges) {
    vector<vector<pair<int, int>>> next(n + 1);
    for (auto& e : edges) next[e[0]].push_back({e[1], e[2]});
    vector<int> dist(n + 1, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> heap;   // distance, node
    dist[1] = 0;
    heap.push({0, 1});
    while (!heap.empty()) {
        auto [d, u] = heap.top(); heap.pop();
        if (d > dist[u]) continue;                 // an outdated entry
        for (auto [v, c] : next[u])
            if (d + c < dist[v]) {
                dist[v] = d + c;
                heap.push({dist[v], v});
            }
    }
    return vector<int>(dist.begin() + 1, dist.end());
}
```

Time $O((n + m) \log n)$.

## Why the nearest node is final

Suppose there were a shorter way to it. That way would have to leave the settled part somewhere, through another open node. But every open node is at least as far away, and the rest of the way cannot shorten it, because no length is negative. So there is no shorter way.

## Outdated entries

A node can get into the heap several times if its distance improves. You cannot change the old entries inside. So leave them, and skip them when they come out: their distance is larger than the noted one.

## Mistakes to avoid

- If you leave out the line with `continue`, the result stays right, but some inputs become very slow.
- In C++ the largest is on top of a `priority_queue`. You need `greater<>`.

## Try next

Return the way itself. For each node remember from where its best distance came.

=== minimum-worst-step-path | silver
You get a grid of heights. You start in the top left cell and want to reach the bottom right one. In each step you go to a cell that shares a side with yours. A step is as hard as the difference between the two heights, and a way is as hard as its **hardest** step. Return how hard the easiest way is.
@sig int easiestWay(vector<vector<int>>& grid)
@ex grid = [[1,4],[2,3]] => 1 :: 1, 2, 3.
@ex grid = [[1,9,1],[2,5,2]] => 3 :: Along the bottom row, 2 to 5 and 5 to 2.
@ex grid = [[5]] => 0
@lim
- The grid has 1 to 100 rows and columns with heights from 1 to 1,000,000
@lesson
## Idea

This is Dijkstra on a grid with one change: the cost of a longer way is not the sum, but the **larger** of the cost so far and the new step.

```cpp
int easiestWay(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();
    vector<vector<int>> cost(m, vector<int>(n, INT_MAX));
    priority_queue<array<int, 3>, vector<array<int, 3>>, greater<>> heap;     // cost, row, column
    cost[0][0] = 0;
    heap.push({0, 0, 0});
    while (true) {
        auto [d, r, c] = heap.top(); heap.pop();
        if (r == m - 1 && c == n - 1) return d;
        if (d > cost[r][c]) continue;
        for (auto [dr, dc] : {pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
            int y = r + dr, x = c + dc;
            if (y < 0 || x < 0 || y >= m || x >= n) continue;
            int now = max(d, abs(grid[y][x] - grid[r][c]));
            if (now < cost[y][x]) { cost[y][x] = now; heap.push({now, y, x}); }
        }
    }
}
```

Time $O(mn \log(mn))$.

## Why Dijkstra may do that

Look at the argument again: it needs only that a way never becomes cheaper when you extend it. For a sum this is true if no edge is negative. For a maximum it is **always** true. So the first time the target comes out of the heap, its cost is final.

## Two other solutions

- **Binary search for the answer:** choose a limit and test with a simple search whether you get through with steps up to this limit. If one limit works, every larger one works too.
- **Union-find:** sort all steps by difficulty and merge cells until start and target are in the same group. This is Kruskal's algorithm, stopped early.

It is good practice to write all three.

## Try next

Now the way should have the smallest **sum** of height differences. Which of the three solutions still work?

=== maximum-walk-score | gold
A directed graph has `n` nodes with the numbers 1 to `n`. An edge `[a, b, x]` leads from `a` to `b` and gives `x` points, which may be negative. You start at node 1 with 0 points, may use every edge as often as you like, and end at node `n`. Return the largest number of points. If it can grow without limit, return -1. Node `n` can always be reached.
@sig long long richestWalk(int n, vector<vector<int>>& edges)
@ex n = 3, edges = [[1,2,4],[2,3,-1],[1,3,2]] => 3
@ex n = 3, edges = [[1,2,1],[2,2,5],[2,3,0]] => -1 :: The loop at 2 brings 5 each time.
@ex n = 3, edges = [[1,3,2],[1,2,1],[2,2,5]] => 2 :: From the loop at 2 there is no way to 3.
@lim
- `n` is between 1 and 2,500, with up to 5,000 edges
- Points are between -1,000,000,000 and 1,000,000,000
@lesson
## Idea

Dijkstra does not work here: a way can get better by becoming longer. Bellman-Ford settles nothing early. It goes over **all** edges again and again and improves whatever can be improved. After `n - 1` rounds every way without repeated nodes has been considered. If something still improves after that, there is a circle that pays off.

But such a circle matters only if you can get from it to node `n`. So first find out which nodes lead there, and ignore all others.

```cpp
long long richestWalk(int n, vector<vector<int>>& edges) {
    vector<vector<int>> before(n + 1);
    for (auto& e : edges) before[e[1]].push_back(e[0]);
    vector<char> useful(n + 1, 0);                 // node n can be reached from here
    vector<int> stack{n};
    useful[n] = 1;
    while (!stack.empty()) {
        int v = stack.back(); stack.pop_back();
        for (int u : before[v]) if (!useful[u]) { useful[u] = 1; stack.push_back(u); }
    }
    const long long NONE = LLONG_MIN;
    vector<long long> score(n + 1, NONE);
    score[1] = 0;
    for (int round = 1; round <= n; round++) {
        bool improved = false;
        for (auto& e : edges) {
            if (score[e[0]] == NONE || !useful[e[1]]) continue;
            if (score[e[0]] + e[2] > score[e[1]]) { score[e[1]] = score[e[0]] + e[2]; improved = true; }
        }
        if (!improved) return score[n];
    }
    return -1;                                     // still improving in round n
}
```

Time $O(nm)$, about 12 million steps.

## Why `n - 1` rounds are enough

After round `r` all ways with up to `r` edges are taken into account. A way without repeated nodes has at most `n - 1` edges. If round `n` still finds something better, the better way repeats a node, and the circle in between has a positive value.

## Mistakes to avoid

- Not every circle that pays off means -1. It must be reachable from node 1 **and** lead to node `n`. The third example shows the trap. The first condition is met because unreached nodes have no score.
- Do not calculate with the value for "not reached".
- The sums need 64 bits.

## Try next

Without any circles there is a much faster way, even with negative numbers. Which order of the nodes do you need? Think of [[critical-path-duration]].

=== all-pairs-shortest-queries | silver | core
An undirected graph has `n` nodes with the numbers 1 to `n`. An edge `[a, b, c]` connects `a` and `b` and has the length `c`. There may be several edges between two nodes. For each query `[a, b]` return the length of the shortest way between the two nodes, or -1 if there is none.
@sig vector<int> distanceAnswers(int n, vector<vector<int>>& edges, vector<vector<int>>& queries)
@ex n = 4, edges = [[1,2,4],[2,3,1],[1,3,9]], queries = [[1,3],[3,3],[4,1]] => [5,0,-1]
@lim
- `n` is between 1 and 250, with up to $n^2$ edges of length 1 to 100,000
- 1 to 100,000 queries
@lesson
## Idea

There are many questions but few nodes. So compute the distance for **every** pair once, and then only look it up. Floyd-Warshall needs three loops for that. Let one node after the other join as a possible stop `k`. For each pair ask: is the way over `k` shorter?

```cpp
vector<int> distanceAnswers(int n, vector<vector<int>>& edges, vector<vector<int>>& queries) {
    const int NONE = 1e9;
    vector<vector<int>> dist(n + 1, vector<int>(n + 1, NONE));
    for (int i = 1; i <= n; i++) dist[i][i] = 0;
    for (auto& e : edges) {
        dist[e[0]][e[1]] = min(dist[e[0]][e[1]], e[2]);
        dist[e[1]][e[0]] = dist[e[0]][e[1]];
    }
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
    vector<int> answers;
    for (auto& q : queries) answers.push_back(dist[q[0]][q[1]] == NONE ? -1 : dist[q[0]][q[1]]);
    return answers;
}
```

Time $O(n^3)$, here about 16 million steps, plus one step per query.

## Why `k` must be the outer loop

After round `k` the table contains the shortest ways that use only the nodes 1 to `k` as stops in between. A new way over `k` consists of two parts, one to `k` and one from `k`. Both use only earlier stops, so both are already in the table. With another order of the loops one of the parts could still be missing.

## Mistakes to avoid

- With several edges between two nodes the shortest one counts, not the last one read.
- `NONE + NONE` must not overflow. With a billion it is two billion, and that just fits into 32 bits.

## Which algorithm when?

| Problem | Algorithm | Why |
| --- | --- | --- |
| [[single-source-shortest-distances]] | Dijkstra | one start, no negative lengths |
| [[minimum-worst-step-path]] | Dijkstra with a maximum | a longer way is never better |
| [[maximum-walk-score]] | Bellman-Ford | negative numbers and circles |
| this one | Floyd-Warshall | all pairs, few nodes |

## Try next

A new edge is added. How do you repair the whole table in $O(n^2)$?
