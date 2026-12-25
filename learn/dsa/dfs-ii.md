# Depth-First Search II
icon: graph
tier: 2
order: 7
needs: dfs-i
line: Leave the simple tree: parent lists, grids and graphs in which ways can meet.
---
Now the input is no longer a tree made of linked nodes. You get a list of parents, a grid or a list of edges, and several ways can lead to the same place. The search still goes to the end of a branch before it turns back. But it needs a memory, or it runs in circles.

| Where you search | What you must remember | Good for |
| --- | --- | --- |
| Tree given as a parent list | build lists of children first, no marks | questions about subtrees |
| Grid or undirected graph | two states: new, visited | connected areas |
| Directed graph | three states: new, on the way, done | finding cycles |

Mark a place when you **enter** it. If you mark it later, two ways can both go in.

In a directed graph two states are not enough. If you reach a place that was finished earlier, all is well. If you reach a place on the path you are standing on right now, you have found a cycle. That is why there is the third state.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Start afresh from each of the $RC$ cells | $O((RC)^2)$ | $O(RC)$ |
| One shared grid of marks | $O(RC)$ | $O(RC)$ |
| Three states on a directed graph | $O(V + E)$ | $O(V)$ |

Use this search to turn a tree into a list, to find connected areas, or to find out who can run into a cycle.

First you answer questions about subtrees, then you measure areas in a grid. The third problem is about cycles in a directed graph.

=== kth-node-in-subtree-preorder | silver | | Tree as a parent list
A tree has `n` nodes with the numbers 0 to `n - 1`. `parent[i]` is the parent of node `i`, and the root has -1. A walk through the subtree of a node visits the node itself first and then, one after the other, the subtrees of its children, the child with the smallest number first.

Each query `[start, k]` asks: which node is the `k`-th one visited when the walk begins at `start`? The first one is `start` itself. If the subtree has fewer than `k` nodes, the answer is -1. Return the answers in the order of the queries.
@sig vector<int> kthVisited(vector<int>& parent, vector<vector<int>>& queries)
@ex parent = [-1,0,0,1,1], queries = [[0,3],[1,3],[2,2]] => [3,4,-1] :: From 0 the walk is 0, 1, 3, 4, 2.
@ex parent = [2,2,-1], queries = [[2,2],[2,3]] => [0,1]
@lim
- 1 to 100,000 nodes and 1 to 100,000 queries
- `k` is between 1 and 100,000
@lesson
## Idea

Walk through the whole tree **once** and write down the order. In this order each subtree is one connected block. It begins at the node itself and is as long as the subtree is large. So the `k`-th node from `start` stands `k - 1` places behind `start`.

```cpp
vector<int> kthVisited(vector<int>& parent, vector<vector<int>>& queries) {
    int n = parent.size();
    vector<vector<int>> children(n);
    vector<int> stack, order, place(n), size(n, 1);
    for (int i = n - 1; i >= 0; i--) {             // largest number first
        if (parent[i] < 0) stack.push_back(i);
        else children[parent[i]].push_back(i);
    }
    while (!stack.empty()) {
        int u = stack.back(); stack.pop_back();
        place[u] = order.size();
        order.push_back(u);
        for (int c : children[u]) stack.push_back(c);
    }
    for (int i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
    vector<int> answers;
    for (auto& q : queries)
        answers.push_back(q[1] <= size[q[0]] ? order[place[q[0]] + q[1] - 1] : -1);
    return answers;
}
```

Time $O(n + q)$: one walk, then one lookup per query.

## Why a subtree is one block

After visiting a node, the walk stays below it until everything there is done. Only then does it go back up. So no foreign node can get in between.

## Details

- **The order of the children.** A stack gives back last what went in first. That is why the children are stored with the largest number first: the smallest one then lies on top.
- **The sizes.** In the written order every child comes after its parent. If you go through it backwards, all children are finished before the parent needs them.
- **No recursion.** The tree can be a chain of 100,000 nodes, and so many open calls may crash.

## Try next

How do you test in one step whether node `v` lies in the subtree of `u`?

=== largest-connected-region | silver | | Search in a grid
You get a grid of 0 and 1. Cells with 1 belong together if they share a side. Touching at a corner is not enough. Return the number of cells in the largest connected area of 1s, or 0 if there is no 1.
@sig int biggestArea(vector<vector<int>>& grid)
@ex grid = [[1,1,0],[0,1,0],[1,0,1]] => 3
@ex grid = [[1,0],[0,1]] => 1 :: The two cells touch only at a corner.
@ex grid = [[0,0]] => 0
@lim
- The grid has 1 to 50 rows and columns
@lesson
## Idea

A grid is a graph too: each cell is a node, and its up to four neighbours are easy to compute. Go through all cells. If you find a 1 that nobody has visited yet, a new area begins. Walk through all of it, mark the cells and count them.

```cpp
int biggestArea(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size(), best = 0;
    vector<vector<char>> seen(m, vector<char>(n, 0));
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (!grid[r][c] || seen[r][c]) continue;
            vector<pair<int, int>> stack{{r, c}};
            seen[r][c] = 1;
            int size = 0;
            while (!stack.empty()) {
                auto [y, x] = stack.back(); stack.pop_back();
                size++;
                for (auto [dy, dx] : {pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
                    int ny = y + dy, nx = x + dx;
                    if (ny < 0 || nx < 0 || ny >= m || nx >= n) continue;
                    if (!grid[ny][nx] || seen[ny][nx]) continue;
                    seen[ny][nx] = 1;              // when it goes in, not when it comes out
                    stack.push_back({ny, nx});
                }
            }
            best = max(best, size);
        }
    return best;
}
```

Every cell is added at most once: $O(mn)$ time and memory.

## Why marks are needed now

In a tree there was only one way to each node. Here a cell sends you to its neighbour, and the neighbour would send you back at once. Without marks the walk never ends.

Set the mark when the cell goes **onto** the stack. If you wait until it comes off, two neighbours can add the same cell, and it is counted twice.

## Good to know

A queue instead of the stack gives the same result. For the question of what is connected, the order does not matter.

## Try next

The grid may be changed, but you have no memory for `seen`. How can the grid mark itself?

=== nodes-that-cannot-reach-a-cycle | silver | | Search in a directed graph
A directed graph has `n` nodes with the numbers 0 to `n - 1`. `graph[i]` lists the nodes to which an edge leads from `i`. A node is safe if every way that starts there ends at some point, at a node without outgoing edges. In other words, no way from it leads into a cycle. An edge from a node to itself is also a cycle. Return all safe nodes in rising order.
@sig vector<int> safeNodes(vector<vector<int>>& graph)
@ex graph = [[1],[2],[1],[4],[]] => [3,4] :: 1 and 2 form a cycle, and 0 runs into it.
@ex graph = [[1,2],[],[2]] => [1] :: 2 leads to itself. 0 can go to 1, but also to 2.
@lim
- 1 to 10,000 nodes and up to 40,000 edges
@lesson
## Idea

Give each node one of three states:

| State | Meaning |
| --- | --- |
| 0 | never visited |
| 1 | on the current way, or already known to be unsafe |
| 2 | finished and safe |

If the search meets a node with state 1, it has found a cycle or a way into one. If it meets a 2, all is well. A node becomes 2 only when all its successors are safe.

```cpp
bool isSafe(int u, vector<vector<int>>& graph, vector<char>& state) {
    if (state[u]) return state[u] == 2;
    state[u] = 1;
    for (int v : graph[u])
        if (!isSafe(v, graph, state)) return false;    // the 1 stays
    state[u] = 2;
    return true;
}

vector<int> safeNodes(vector<vector<int>>& graph) {
    vector<char> state(graph.size(), 0);
    vector<int> safe;
    for (int u = 0; u < (int)graph.size(); u++)
        if (isSafe(u, graph, state)) safe.push_back(u);
    return safe;
}
```

Each node and each edge is handled once: $O(V + E)$.

## Why two states are not enough

Suppose the edges are 0 to 1, 0 to 2 and 1 to 2. The search comes to 2 twice, but there is no cycle. "Visited before" is harmless as long as the node is finished. Only a node on the **current** way closes a circle.

## Why the 1 may stay

If the search finds a cycle, it returns at once, and all nodes on the way keep the 1. That is right: they all lead into this cycle. So 1 may later be read as unsafe.

## Mistakes to avoid

- **All** ways have to end. One good way is not enough.
- A node behind a cycle can be safe. What counts is where you can go, not where you come from.

## Looking back at this topic

| Problem | What you have to remember |
| --- | --- |
| [[kth-node-in-subtree-preorder]] | the order and the sizes |
| [[largest-connected-region]] | visited or not |
| this one | new, on the way, done |

## Try next

Return the nodes of one cycle. What stands on the current way at the moment when you meet a 1?
