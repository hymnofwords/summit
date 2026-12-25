# Tree DP
icon: treedp
tier: 3
order: 7
needs: linear-dp, dfs-ii
line: Solve each subtree once, and let the parent choose from the results.
---
On a tree, dynamic programming goes from the leaves to the root. Every node gets the finished answers of its children and builds its own from them. This works because subtrees do not influence each other: they meet only in their parent.

| Kind | What a node hands up | Example |
| --- | --- | --- |
| A pair of values | best with this node, best without it | selection without neighbours |
| Return one, track another | the best single branch, with the best total kept aside | path with the largest sum |
| Rerooting | in a second pass the parent hands down its side | distances from every node |

The usual mistake is to take what a node hands up for the final answer. A path can use two branches of a node. But if it goes on to the parent, only **one** of them may be part of it. So hand up the best single branch, and note the best path with two branches separately.

If every node wants an answer as if **it** were the root, you do not need to start again from each. A second pass from top to bottom gives every child what lies outside its own subtree. That is called rerooting.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Try all selections | $O(2^n)$ | $O(n)$ |
| A new search from every node | $O(n^2)$ | $O(n)$ |
| Once up, and if needed once down | $O(n)$ | $O(n)$ |

Use it when the input is a tree and the answer of a node depends on its subtree: a best selection, a heaviest path, or a sum over all nodes.

First you take or leave nodes. Then you choose edges that do not touch, and compute the distances from every node. In the last problem you return one value and track another.

=== maximum-non-adjacent-tree-sum | silver
You get the root of a binary tree whose values are not negative. Choose nodes so that no chosen node is the parent of another chosen one. Return the largest possible sum.
@sig int bestTreeApart(TreeNode* root)
@ex root = [4,5,6,1,null,null,2] => 11 :: 5 and 6.
@ex root = [10,1,null,1,null,10] => 20 :: The top and the bottom of the chain.
@lim
- The tree has 1 to 10,000 nodes with values from 0 to 10,000
@lesson
## Idea

This is [[maximum-non-adjacent-sum]] on a tree. Each node hands up two numbers: the best sum of its subtree if it **is** chosen, and if it is **not**.

- Chosen: its value, and both children must stay out.
- Not chosen: each child may do what is best for it.

```cpp
pair<int, int> choose(TreeNode* node) {            // {with this node, without it}
    if (!node) return {0, 0};
    auto [lWith, lWithout] = choose(node->left);
    auto [rWith, rWithout] = choose(node->right);
    return {node->val + lWithout + rWithout, max(lWith, lWithout) + max(rWith, rWithout)};
}

int bestTreeApart(TreeNode* root) {
    auto [with, without] = choose(root);
    return max(with, without);
}
```

Every node is visited once: $O(n)$.

## Why not simply every second level

It never chooses neighbours, but it is not always best. In the chain 10, 1, 1, 10 both kinds of levels give 11. The best choice leaves out two levels in a row and gets 20.

## Why two numbers

The parent must know whether the child was chosen. One number "best sum of the subtree" does not say that. Computing it again and again with a look at the grandchildren also works, but without storing it takes far too long.

## Good to know

If a tree is a long chain, the recursion goes as deep as there are nodes. With 10,000 this is fine in C++. For more, create a list with parents before children and go through it backwards.

## Try next

Negative values are allowed now. Does the code still give the right answer?

=== maximum-tree-matching | silver
A tree has `n` nodes with the numbers 1 to `n`. It is given by its `n - 1` edges. Choose as many edges as possible so that no two of them share a node. Return their number.
@sig int mostPairs(vector<vector<int>>& edges)
@ex edges = [[1,2],[2,3],[3,4]] => 2 :: The first and the last edge.
@ex edges = [[1,2],[1,3],[1,4]] => 1 :: All edges need node 1.
@ex edges = [] => 0
@lim
- The tree has 1 to 200,000 nodes
@lesson
## Idea

Think of pairs: every chosen edge joins two nodes that belong to nobody else. Begin at the leaves. A leaf has only one possible partner, its parent. If the parent is still free, pair them. Then go on upwards in the same way.

```cpp
int mostPairs(vector<vector<int>>& edges) {
    int n = edges.size() + 1, pairs = 0;
    vector<vector<int>> near(n + 1);
    for (auto& e : edges) { near[e[0]].push_back(e[1]); near[e[1]].push_back(e[0]); }
    vector<int> parent(n + 1, 0), order{1};
    for (size_t i = 0; i < order.size(); i++)
        for (int v : near[order[i]])
            if (v != parent[order[i]]) { parent[v] = order[i]; order.push_back(v); }
    vector<char> taken(n + 1, 0);
    for (int i = n - 1; i > 0; i--) {              // children before parents
        int v = order[i];
        if (!taken[v] && !taken[parent[v]]) { taken[v] = taken[parent[v]] = 1; pairs++; }
    }
    return pairs;
}
```

Time $O(n)$.

## Why pairing at once is right

Take a best solution in which the free node `v` has no partner, although its parent `p` is free from below. If `p` is paired with someone else, say its own parent, replace this edge by the one between `v` and `p`. The number stays the same, and a node further up becomes free. That can only help. So there is always a best solution with our edge.

## The way with two numbers

As in the last problem, you could hand up two values: the best number of edges if this node is still free, and if it is taken. They never differ by more than 1, and so the simple rule above is enough. If the edges had **weights**, the rule would fail and you would need both numbers.

## How a list replaces the recursion

`order` contains each parent before its children. Read backwards, all children come first. This gives you the order "from the leaves up" without a deep call stack.

## Try next

Each edge has a weight, and the largest total is wanted. Write the version with two numbers per node.

=== total-distance-from-each-node | gold
A tree has `n` nodes with the numbers 0 to `n - 1`, given by its `n - 1` undirected edges. For each node add up the distances to all other nodes, counted in edges. Return the list of these sums.
@sig vector<int> distanceSums(int n, vector<vector<int>>& edges)
@ex n = 4, edges = [[0,1],[1,2],[1,3]] => [5,3,5,5]
@ex n = 1, edges = [] => [0]
@lim
- `n` is between 1 and 30,000
@lesson
## Idea

One search gives the sum for node 0. For all other nodes there is a shortcut. If you move from a node to its child `v`, all nodes in the subtree of `v` come 1 closer, and all others move 1 away. If the subtree has `size[v]` nodes:

$$\text{sum}[v] = \text{sum}[\text{parent}] - \text{size}[v] + (n - \text{size}[v])$$

So go through the tree once from the bottom to the top to find the sizes, and once from the top to the bottom to hand down the sums.

```cpp
vector<int> distanceSums(int n, vector<vector<int>>& edges) {
    vector<vector<int>> near(n);
    for (auto& e : edges) { near[e[0]].push_back(e[1]); near[e[1]].push_back(e[0]); }
    vector<int> parent(n, -1), order{0}, size(n, 1), depth(n, 0), sum(n, 0);
    for (size_t i = 0; i < order.size(); i++)
        for (int v : near[order[i]])
            if (v != parent[order[i]]) {
                parent[v] = order[i];
                depth[v] = depth[order[i]] + 1;
                sum[0] += depth[v];
                order.push_back(v);
            }
    for (int i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
    for (int i = 1; i < n; i++) {
        int v = order[i];
        sum[v] = sum[parent[v]] + n - 2 * size[v];
    }
    return sum;
}
```

Time $O(n)$. A search from every node would take $O(n^2)$, here almost a billion steps.

## What rerooting means

You pretend that the root moves along one edge and ask only for the **difference**. Here it depends on just one number, the size of the subtree. That is why one step per edge is enough.

## Compared with the largest distance

In [[max-distance-from-each-node]] the same question was asked for the largest distance instead of the sum. A maximum cannot be corrected by adding and subtracting. There the two ends of the longest path helped.

## Mistakes to avoid

Go from top to bottom in the last loop. The sum of the parent must be finished before the child uses it.

## Try next

The edges have lengths. What replaces the 1 in the difference?

=== maximum-tree-path-sum | silver
You get the root of a binary tree. A path goes from node to node along the edges and visits no node twice. It may begin and end anywhere, and it does not have to pass through the root. It contains at least one node. Return the largest sum of values on a path. Values may be negative.
@sig int heaviestWay(TreeNode* root)
@ex root = [-2,4,5] => 7 :: 4 - 2 + 5.
@ex root = [1,-8,6,null,null,3,2] => 11 :: 3 + 6 + 2 turns at the 6.
@ex root = [-3] => -3
@lim
- The tree has 1 to 30,000 nodes with values from -1,000 to 1,000
@lesson
## Idea

This is [[longest-path-in-binary-tree]] with values instead of lengths. Every path has a highest node, where it turns. For each node compute the best sum of a branch that starts there and goes down. The best path that turns here is the node plus both branches. A branch with a negative sum is simply left out.

```cpp
int branch(TreeNode* node, int& best) {
    if (!node) return 0;
    int l = max(0, branch(node->left, best));      // a negative branch is not worth it
    int r = max(0, branch(node->right, best));
    best = max(best, node->val + l + r);           // the path that turns here
    return node->val + max(l, r);                  // the parent can use one side only
}

int heaviestWay(TreeNode* root) {
    int best = INT_MIN;
    branch(root, best);
    return best;
}
```

Time $O(n)$.

## Two values again

- **Returned:** the best sum of a single branch, because only that can be continued by the parent.
- **Tracked:** the best sum of a finished path, with one or two branches.

If a node returned the path with both branches, the parent would build a path with a fork.

## Mistakes to avoid

- `best` starts with the smallest possible number. If all values are negative, the answer is the largest of them and not 0.
- The 0 in `max(0, ...)` means "do not go there". The node itself must always be in.

## Looking back at this topic

| Problem | What goes up | What else |
| --- | --- | --- |
| [[maximum-non-adjacent-tree-sum]] | with and without this node | nothing |
| [[maximum-tree-matching]] | is this node still free? | a counter |
| [[total-distance-from-each-node]] | size of the subtree | a second pass down |
| this one | best single branch | the best path, kept aside |

## Try next

Return the path itself, as a list of values from one end to the other.
