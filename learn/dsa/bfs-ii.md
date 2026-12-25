# Breadth-First Search II
icon: grid
tier: 2
order: 8
needs: bfs-i
line: Find the fewest steps in grids, in graphs and in situations that carry extra information.
---
In a grid or graph many ways lead to the same place. Breadth-first search spreads like a wave: first everything 1 step away, then everything 2 steps away. So it still finds the shortest way, provided that no place gets into the queue twice.

| Where you search | What one place is | Its neighbours |
| --- | --- | --- |
| Grid | a cell (row, column) | four or eight fixed steps |
| Graph | a node number | from the list of edges |
| Situations | for example (cell, budget left) | all allowed next situations |

The most important rule: mark a place when it goes **into** the queue, not when it comes out. Otherwise several neighbours add it before its turn comes, and the queue fills up with copies.

Two ways to start appear again and again. Put **all** starting points in at the beginning, and you get the distance to the nearest of them. Or search twice: once from anywhere, then from the farthest place you found. In a tree this gives the longest path.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Grid, with one or many starts | $O(RC)$ | $O(RC)$ |
| Graph with lists of neighbours | $O(V + E)$ | $O(V)$ |
| Cells with up to $B$ budgets | $O(RC \cdot B)$ | $O(RC \cdot B)$ |

Use it when every step costs the same and you want the fewest steps, or the time until something has spread everywhere.

The ladder starts in grids, with several sources and with the jumps of a knight. Then you measure distances in trees. In the last problem the walk carries a budget.

=== grid-propagation-time | bronze | core | Search in a grid
A grid contains 0 for an empty cell, 1 for a clean cell and 2 for an infected cell. In each step every infected cell infects all clean cells that share a side with it. Empty cells are like walls: they are never infected, and nothing gets through them. Return after how many steps no clean cell is left. If some clean cell can never be reached, return -1. If there are no clean cells at the start, return 0.
@sig int spreadTime(vector<vector<int>>& grid)
@ex grid = [[2,1,1],[0,1,0],[1,1,2]] => 2 :: Both corners spread at the same time.
@ex grid = [[2,0,1]] => -1
@ex grid = [[0,2]] => 0
@lim
- The grid has 1 to 10 rows and columns
@lesson
## Idea

Put **all** infected cells into the queue at the start. Then each round of the search is one step of the infection. Count the clean cells and stop when none are left.

```cpp
int spreadTime(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size(), clean = 0, steps = 0;
    queue<pair<int, int>> q;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 2) q.push({r, c});
            clean += grid[r][c] == 1;
        }
    while (clean && !q.empty()) {
        steps++;
        for (int left = q.size(); left > 0; left--) {
            auto [r, c] = q.front(); q.pop();
            for (auto [dr, dc] : {pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
                int y = r + dr, x = c + dc;
                if (y < 0 || x < 0 || y >= m || x >= n || grid[y][x] != 1) continue;
                grid[y][x] = 2;                    // infected as soon as it enters the queue
                clean--;
                q.push({y, x});
            }
        }
    }
    return clean ? -1 : steps;
}
```

Every cell goes into the queue once: $O(mn)$, no matter how many sources there are.

## Why several starts work

Imagine one extra cell that is connected to all sources. A search from there reaches all sources first, then everything one step away from any of them. This is exactly what the filled queue does.

Starting one search per source and taking the best distance would also be right, but much slower.

## Two ways to end

- `clean` becomes 0: the answer is the number of steps. The test in the loop prevents an extra empty round.
- The queue is empty but clean cells are left: nobody can reach them.

## Try next

Return for each cell the step in which it was infected.

=== min-knight-steps-on-grid | silver | | Search in a grid
A board has `n` rows and `n` columns, numbered from 0. A knight stands in row `r1` and column `c1`. One jump changes one of the two numbers by 2 and the other by 1. The knight must stay on the board. Return the smallest number of jumps to row `r2` and column `c2`, or -1 if it cannot get there. If both places are the same, the answer is 0.
@sig int knightJumps(int n, int r1, int c1, int r2, int c2)
@ex n = 5, r1 = 0, c1 = 0, r2 = 4, c2 = 4 => 4
@ex n = 3, r1 = 1, c1 = 1, r2 = 0, c2 = 0 => -1 :: From the middle there is no jump at all.
@ex n = 4, r1 = 2, c1 = 3, r2 = 2, c2 = 3 => 0
@lim
- `n` is between 1 and 1,000
@lesson
## Idea

Each cell is a node and each of the up to eight jumps is an edge. All jumps cost the same. So breadth-first search finds the shortest way, and the distance at which the goal first appears is the answer.

```cpp
int knightJumps(int n, int r1, int c1, int r2, int c2) {
    vector<int> dist(n * n, -1);
    queue<pair<int, int>> q;
    dist[r1 * n + c1] = 0;
    q.push({r1, c1});
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        if (r == r2 && c == c2) return dist[r * n + c];
        for (int dr : {-2, -1, 1, 2})
            for (int dc : {-2, -1, 1, 2}) {
                int y = r + dr, x = c + dc;
                if (abs(dr) == abs(dc) || y < 0 || x < 0 || y >= n || x >= n) continue;
                if (dist[y * n + x] >= 0) continue;
                dist[y * n + x] = dist[r * n + c] + 1;
                q.push({y, x});
            }
    }
    return -1;
}
```

At most $n^2$ cells with eight jumps each: $O(n^2)$.

## A graph that nobody gives you

There is no list of edges here, only a rule for the next places. Most real tasks look like this. Building the graph first would cost memory for eight million edges, and you do not need it.

## One array for two jobs

`dist` holds the distance and is the mark at the same time: -1 means "never seen". One array fewer, and the two can never contradict each other.

## Try next

Search from both ends at once and stop when the two waves meet. Why does that save so much work on a large board?

=== tree-diameter | silver | | Search in a graph
A tree has `n` nodes with the numbers 1 to `n`. It is given by its `n - 1` undirected edges `[a, b]`. Return the number of edges on the longest path between any two nodes.
@sig int widestSpan(int n, vector<vector<int>>& edges)
@ex n = 6, edges = [[1,2],[2,3],[3,4],[2,5],[5,6]] => 4 :: From 4 over 3, 2 and 5 to 6.
@ex n = 1, edges = [] => 0
@lim
- `n` is between 1 and 200,000
@lesson
## Idea

Search twice. Start anywhere and find the farthest node. Then start from that node and find the farthest from there. This second distance is the answer.

```cpp
vector<int> distances(int start, vector<vector<int>>& near) {
    vector<int> dist(near.size(), -1), order{start};
    dist[start] = 0;
    for (size_t i = 0; i < order.size(); i++)
        for (int v : near[order[i]])
            if (dist[v] < 0) { dist[v] = dist[order[i]] + 1; order.push_back(v); }
    return dist;
}

int widestSpan(int n, vector<vector<int>>& edges) {
    vector<vector<int>> near(n + 1);
    for (auto& e : edges) { near[e[0]].push_back(e[1]); near[e[1]].push_back(e[0]); }
    auto first = distances(1, near);
    int end = max_element(first.begin(), first.end()) - first.begin();
    auto second = distances(end, near);
    return *max_element(second.begin(), second.end());
}
```

Two searches, $O(n)$ each.

## Why the farthest node is an end

Let `s` be the start, `u` the farthest node from `s`, and let `a` to `b` be a longest path. Follow the way from `s` to this path. Suppose it meets the path at a node `p`. Then from `p` the node `u` is at least as far away as `a` and `b` are, since otherwise one of them would be farther from `s` than `u`. So you can replace one of the two ends by `u`, and the path gets no shorter. Hence there is a longest path that ends in `u`.

This works in trees only. In a graph with cycles there are several ways between two nodes, and the argument fails.

## Good to know

- `order` is a queue that never deletes anything. An index runs through it while new nodes are added at the end.
- The edges have no direction, so enter each one on both sides. Even in a tree you need the mark now, because your parent is also in the list.
- Depth-first search as in [[longest-path-in-binary-tree]] works too.

## Try next

Test the method on a ring of five nodes. What does it say, and what is right?

=== max-distance-from-each-node | silver | | Search in a graph
A tree has `n` nodes with the numbers 1 to `n`, given by its `n - 1` undirected edges `[a, b]`. For each node find the distance to the node farthest from it, counted in edges. Return a list with the answers for node 1 to node `n`.
@sig vector<int> farthestFromEach(int n, vector<vector<int>>& edges)
@ex n = 4, edges = [[1,2],[2,3],[2,4]] => [2,1,2,2]
@ex n = 5, edges = [[1,2],[2,3],[3,4],[4,5]] => [4,3,2,3,4]
@ex n = 1, edges = [] => [0]
@lim
- `n` is between 1 and 200,000
@lesson
## Idea

In [[tree-diameter]] you found the two ends of a longest path. They are all you need: for **every** node, the farthest node is one of these two ends. So search from both ends and take the larger distance for each node.

```cpp
vector<int> distances(int start, vector<vector<int>>& near) {
    vector<int> dist(near.size(), -1), order{start};
    dist[start] = 0;
    for (size_t i = 0; i < order.size(); i++)
        for (int v : near[order[i]])
            if (dist[v] < 0) { dist[v] = dist[order[i]] + 1; order.push_back(v); }
    return dist;
}

vector<int> farthestFromEach(int n, vector<vector<int>>& edges) {
    vector<vector<int>> near(n + 1);
    for (auto& e : edges) { near[e[0]].push_back(e[1]); near[e[1]].push_back(e[0]); }
    auto any = distances(1, near);
    int u = max_element(any.begin(), any.end()) - any.begin();
    auto fromU = distances(u, near);
    int v = max_element(fromU.begin(), fromU.end()) - fromU.begin();
    auto fromV = distances(v, near);
    vector<int> answers;
    for (int i = 1; i <= n; i++) answers.push_back(max(fromU[i], fromV[i]));
    return answers;
}
```

Three searches instead of `n`. One search per node would mean 40 billion steps here.

## Why the two ends are enough

The earlier argument showed: from any start, some farthest node is an end of a longest path. It also shows that for a fixed longest path with the ends `u` and `v`, one of the two is as far away as anything else. If another node `w` were farther from your node than both ends, you could build a path to `w` that is longer than the longest one.

## Good to know

The middle of the longest path has the smallest of all answers. It is the centre of the tree, and its answer is half the longest path, rounded up.

## Try next

The edges have different lengths now. Which part of the solution must change, and which part stays?

=== shortest-grid-path-with-limited-blocks | gold | | Search in situations
You get a grid of 0 (free) and 1 (blocked) and a number `k`. You start in the top left corner and want to reach the bottom right one. In each step you go to a cell that shares a side with yours. You may enter blocked cells, but at most `k` times on the whole way. Return the smallest number of steps, or -1 if it cannot be done. Both corners are free.
@sig int fewestSteps(vector<vector<int>>& grid, int k)
@ex grid = [[0,1,0],[0,1,0]], k = 1 => 3 :: Straight through one blocked cell.
@ex grid = [[0,1,1],[1,1,0]], k = 1 => -1 :: Every way enters at least two blocked cells.
@lim
- The grid has 1 to 40 rows and columns
- `k` is between 1 and the number of cells
@lesson
## Idea

Standing on a cell with 3 passes left is different from standing there with none. So a node of the search is not a cell but a **situation**: cell and passes left. The rest is ordinary breadth-first search.

One observation saves a lot of work. If you come to a cell later than before and have no more passes left than back then, the visit is useless. So remember for each cell only the largest number of passes that anyone has had there.

```cpp
int fewestSteps(vector<vector<int>>& grid, int k) {
    int m = grid.size(), n = grid[0].size();
    if (k >= m + n - 2) return m + n - 2;          // enough for the direct way
    vector<vector<int>> most(m, vector<int>(n, -1));
    queue<array<int, 3>> q;
    q.push({0, 0, k});
    most[0][0] = k;
    for (int steps = 0; !q.empty(); steps++)
        for (int left = q.size(); left > 0; left--) {
            auto [r, c, passes] = q.front(); q.pop();
            if (r == m - 1 && c == n - 1) return steps;
            for (auto [dr, dc] : {pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
                int y = r + dr, x = c + dc;
                if (y < 0 || x < 0 || y >= m || x >= n) continue;
                int rest = passes - grid[y][x];
                if (rest < 0 || rest <= most[y][x]) continue;
                most[y][x] = rest;
                q.push({y, x, rest});
            }
        }
    return -1;
}
```

At worst there are $O(mn \cdot k)$ situations. With the rule above it is usually far fewer.

## Why you may drop the useless visits

An earlier visitor to the same cell had at least as many passes left. Whatever you could do from here, that visitor could do too, and would arrive no later. So the shortest way is not lost.

A simple mark per cell would be **wrong**. Somebody who arrives early but has used up all passes would block the later one who still has some.

## The first line

The direct way has `m + n - 2` steps. If `k` is at least that large, blocked cells do not matter at all. No way can be shorter.

## Both parts at a glance

| Problem | One place is | New idea |
| --- | --- | --- |
| [[minimum-depth-of-binary-tree]] | a tree node | stop at the first hit |
| [[same-depth-different-parent]] | a tree node | look into a row |
| [[binary-tree-level-order]] | a tree node | return the rows |
| [[grid-propagation-time]] | a cell | many starts |
| [[min-knight-steps-on-grid]] | a cell | edges made by a rule |
| [[tree-diameter]] | a graph node | search twice |
| [[max-distance-from-each-node]] | a graph node | two ends are enough for all |
| this one | cell and passes left | the situation is the node |

## Try next

Turn it around: you may take at most `S` steps and want to enter as few blocked cells as possible. What is the situation now?
