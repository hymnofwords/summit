# Depth-First Search I
icon: tree
tier: 2
order: 5
needs: stacks-queues
line: Let every node of a tree build its answer from the answers of its children.
---
Depth-first search goes down one branch until it ends, and only then turns back. On a binary tree this is plain recursion. Only one way leads from the root to each node, so you cannot arrive twice and do not have to mark anything.

| Kind | What a call does | Good for |
| --- | --- | --- |
| From the bottom up | returns a value made from the two children | depth, size, sum of a subtree |
| Return one, track another | returns one branch, keeps the best total aside | longest path |
| Note on the way down | stores the parent or the depth of each node | distance between two nodes |

What a call returns is the heart of it. A call is finished only after both children are finished, so their results are ready when you need them.

Sometimes the answer is not what the parent needs. The longest path through a node uses both children, but the parent can only continue **one** of them. Then return the one branch and keep the best answer in a variable outside.

| Approach | Time | Call stack |
| --- | --- | --- |
| Compute every subtree again for each node | $O(n^2)$ | $O(h)$ |
| One pass, balanced tree | $O(n)$ | $O(\log n)$ |
| One pass, tree like a chain | $O(n)$ | $O(n)$ |

Here $h$ is the height of the tree. Use this search when the answer of a node depends on its subtrees, or when you want to know parents and depths after one pass.

First the depth of a tree rises from the children. Then comes the longest path, where answer and return value differ. At the end you use parents and depths to measure a distance.

=== maximum-depth-of-binary-tree | bronze | core
You get the root of a binary tree. Return its depth: the number of nodes on the longest way from the root down to a leaf. An empty tree has depth 0.

In the examples a tree is written row by row. `null` marks a missing child, and missing children at the very end are left out. Your function gets the finished tree.
@sig int depthOf(TreeNode* root)
@ex root = [5,3,8,null,4] => 3 :: The way 5, 3, 4.
@ex root = [] => 0
@lim
- The tree has 0 to 10,000 nodes
@lesson
## Idea

Ask both children for their depth. The larger one plus 1 for yourself is your answer. A missing child has depth 0.

```cpp
int depthOf(TreeNode* root) {
    if (!root) return 0;
    return 1 + max(depthOf(root->left), depthOf(root->right));
}
```

Every node is visited once: $O(n)$ time. The call stack grows with the height of the tree.

## When does the work happen?

Not on the way down, but on the way back. A node can only compute its answer when both children have answered. This order, children before parent, is called **postorder**.

## Trees like chains

If every node has only one child, 10,000 nodes mean 10,000 open calls. C++ can handle that, but with a million it may crash. Then use your own stack of pairs of a node and its depth. The depth is written down on the way down, and the largest one is the answer. The order does not matter, because a maximum does not care.

Counting the levels with breadth-first search also works.

## Try next

Find the depth of the **nearest** leaf. Why is `1 + min(left, right)` wrong if a node has only one child?

=== longest-path-in-binary-tree | bronze
You get the root of a binary tree with at least one node. Return the length of the longest path between any two nodes, counted in edges. The path does not have to pass through the root. With a single node the length is 0.
@sig int longestWay(TreeNode* root)
@ex root = [1,2,3,4,5,null,null,6] => 4 :: From 6 over 4, 2 and 1 to 3.
@ex root = [1,2,null,3,4,5,null,null,6] => 4 :: From 5 to 6. The turning point is 2, not the root.
@ex root = [9] => 0
@lim
- The tree has 1 to 10,000 nodes
@lesson
## Idea

Every path has a highest node, where it turns from going up to going down. For this node the best path is as long as the way down on the left plus the way down on the right. So compute that for every node and keep the largest value.

```cpp
int reach(TreeNode* node, int& best) {             // how many nodes deep it goes from here
    if (!node) return 0;
    int l = reach(node->left, best), r = reach(node->right, best);
    best = max(best, l + r);                       // the path that turns here
    return 1 + max(l, r);                          // the parent can use one side only
}

int longestWay(TreeNode* root) {
    int best = 0;
    reach(root, best);
    return best;
}
```

One pass, $O(n)$ time.

## Two different values

The call **returns** the longest way down, because that is what the parent can extend. A path that has already turned cannot go on upwards. The **answer** is kept in `best`. If you mix the two up, you get paths with a fork in them.

## Nodes or edges

`reach` counts nodes. From a node, the way through a child with `l` nodes has exactly `l` edges, namely the one to the child and those below it. That is why `l + r` is the number of edges, and no `+ 1` is needed.

## Mistakes to avoid

Do not look only at the root. If the root has one long, heavily branched side, the longest path may lie completely in it.

## Try next

Give each node a value, possibly negative, and look for the path with the largest sum. What do you do with a branch whose best sum is negative? This is [[maximum-tree-path-sum]].

=== distance-between-tree-nodes | silver
You get the root of a binary tree in which all values are different, and two different values `a` and `b` that both occur in it. Return the number of edges between their nodes. A node knows its children but not its parent.
@sig int stepsBetween(TreeNode* root, int a, int b)
@ex root = [10,4,7,1,6], a = 1, b = 7 => 3 :: 1, 4, 10, 7.
@ex root = [10,4,7,1,6], a = 6, b = 4 => 1
@lim
- The tree has 2 to 10,000 nodes with different values from 1 to 100,000
@lesson
## Idea

From `a` you can only go down, but `b` may lie elsewhere. So first walk through the tree once and write down the parent and the depth of every node. Then climb. The deeper one goes up until both are at the same height. After that both go up together until they meet. Count the steps.

```cpp
int stepsBetween(TreeNode* root, int a, int b) {
    unordered_map<int, int> parent, depth{{root->val, 0}};
    vector<TreeNode*> stack{root};
    while (!stack.empty()) {
        TreeNode* node = stack.back(); stack.pop_back();
        for (TreeNode* child : {node->left, node->right}) {
            if (!child) continue;
            parent[child->val] = node->val;
            depth[child->val] = depth[node->val] + 1;
            stack.push_back(child);
        }
    }
    int steps = 0;
    while (a != b) {
        if (depth[a] < depth[b]) swap(a, b);
        a = parent[a];                             // the deeper one climbs
        steps++;
    }
    return steps;
}
```

Time and memory are $O(n)$.

## Why they meet at the right place

The place where they meet is the lowest node that lies above both of them (a node counts as above itself). The only path between the two goes through it. If one lies directly above the other, only the lower one climbs.

The loop always moves the deeper of the two. If both are equally deep, either may go first, because the other follows in the next step.

## Good to know

Using the values as keys is allowed only because they are all different. Otherwise use the pointers.

## Looking back at this topic

| Problem | What a node does |
| --- | --- |
| [[maximum-depth-of-binary-tree]] | returns its answer |
| [[longest-path-in-binary-tree]] | returns one branch, tracks the answer |
| this one | is written down on the way, used afterwards |

## Try next

A hundred thousand pairs are asked about the same tree, and the tree is a long chain. How can you climb in large jumps?
