# Breadth-First Search I
icon: layers
tier: 2
order: 6
needs: stacks-queues
line: Walk through a tree row by row with a queue, so that the nearest comes first.
---
Breadth-first search visits a tree one row after the other. Its tool is a queue: take the oldest node out at the front, put its children in at the back. In this way all nodes of depth 3 come out before the first node of depth 4.

| Kind | What each round does | Good for |
| --- | --- | --- |
| Stop early | end at the first hit | nearest leaf |
| Look at a row | compare nodes of the same depth | cousins, averages of a row |
| Collect rows | write each row into its own list | rows in order, zigzag |

The loop is always the same. Read how many nodes are in the queue, take out exactly that many and add their children. **One round is one row.** So you always know how deep you are. As long as you are in a tree, you need no marks for visited nodes. That comes in the second part.

| Approach | Time | Extra memory |
| --- | --- | --- |
| Depth-first through the whole tree | $O(n)$ | $O(h)$, the height |
| Breadth-first through all rows | $O(n)$ | $O(w)$, the widest row |
| Breadth-first, stop at the first hit | only the nodes above the hit | $O(w)$ |

Prefer it to depth-first search whenever the question is about depth. The first hit is the nearest one, so you can stop at once and skip the rest of the tree.

You begin with the nearest leaf. Then you check whether two nodes stand in the same row, and finally you return the rows themselves.

=== minimum-depth-of-binary-tree | bronze | core
You get the root of a binary tree. Return the number of nodes on the shortest way from the root to a leaf. A leaf is a node without any children, so a node with one child is not a leaf. An empty tree has the answer 0.
@sig int nearestLeaf(TreeNode* root)
@ex root = [4,2,9,null,null,7,5] => 2 :: The 2 is a leaf in the second row.
@ex root = [1,null,2,null,3] => 3 :: Only the 3 is a leaf.
@ex root = [] => 0
@lim
- The tree has 0 to 100,000 nodes
@lesson
## Idea

Go through the tree row by row. The first leaf you take out of the queue is the nearest one, so its row is the answer.

```cpp
int nearestLeaf(TreeNode* root) {
    if (!root) return 0;
    queue<TreeNode*> q;
    q.push(root);
    for (int row = 1; ; row++)
        for (int left = q.size(); left > 0; left--) {
            TreeNode* node = q.front(); q.pop();
            if (!node->left && !node->right) return row;
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
}
```

At worst this is $O(n)$. If there is a leaf near the top, the huge rest is never touched. Depth-first search would have to look at everything.

## The short formula that is wrong

`1 + min(left, right)` looks like the twin of [[maximum-depth-of-binary-tree]]. But if a child is missing, its depth 0 wins, and a node with one child is taken for a leaf. In the second example you would get 1 instead of 3. A missing child is not a way to a leaf.

## Good to know

- The size of the queue must be read **before** the round. During the round it changes.
- A chain of 100,000 nodes is no danger here, because there is no recursion.

## Try next

Return the value of the nearest leaf, and the leftmost one if there are several. Do you have to change anything besides the return?

=== same-depth-different-parent | bronze
You get the root of a binary tree in which all values are different, and two different values `x` and `y` that both occur. Return `true` if their nodes are in the same row but have different parents.
@sig bool areCousins(TreeNode* root, int x, int y)
@ex root = [1,2,3,4,null,null,5], x = 4, y = 5 => true
@ex root = [1,2,3], x = 3, y = 2 => false :: They have the same parent.
@ex root = [1,2,3,4], x = 3, y = 4 => false :: Different rows.
@lim
- The tree has 2 to 100 nodes with different values from 1 to 100
@lesson
## Idea

Go through the tree row by row. While you take a node out, check whether `x` and `y` are both its children: then the answer is no. After each row look at whom you have found. Both: yes. Only one: no.

```cpp
bool areCousins(TreeNode* root, int x, int y) {
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        bool sawX = false, sawY = false;
        for (int left = q.size(); left > 0; left--) {
            TreeNode* node = q.front(); q.pop();
            sawX |= node->val == x;
            sawY |= node->val == y;
            if (node->left && node->right) {
                int l = node->left->val, r = node->right->val;
                if ((l == x && r == y) || (l == y && r == x)) return false;
            }
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
        if (sawX || sawY) return sawX && sawY;
    }
    return false;
}
```

Time $O(n)$, memory for the widest row.

## Why the parent is asked

In the queue, brothers and cousins look the same: both are in the same row. Only the parent knows which two belong together. So the test must happen while the parent is in your hand.

## Why you may stop early

All values are different. If only one of the two was found in a row, the other cannot be in it any more. It is deeper, so the answer is final.

## Mistakes to avoid

Look at both children only if both exist. Reading the value of a missing node crashes.

## Try next

Return the row in which the two are cousins, or -1.

=== binary-tree-level-order | bronze | core
You get the root of a binary tree. Return its values row by row, from top to bottom: one list per row, each from left to right. An empty tree gives an empty list.
@sig vector<vector<int>> rowsOf(TreeNode* root)
@ex root = [6,2,9,null,4] => [[6],[2,9],[4]]
@ex root = [] => []
@lim
- The tree has 0 to 2,000 nodes
@lesson
## Idea

This is the basic loop itself. Each round takes one complete row out of the queue and writes it down.

```cpp
vector<vector<int>> rowsOf(TreeNode* root) {
    vector<vector<int>> rows;
    queue<TreeNode*> q;
    if (root) q.push(root);
    while (!q.empty()) {
        rows.push_back({});
        for (int left = q.size(); left > 0; left--) {
            TreeNode* node = q.front(); q.pop();
            rows.back().push_back(node->val);
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
    }
    return rows;
}
```

Every node goes in once and out once: $O(n)$. In a full tree the last row holds about half of all nodes, so the queue can get that long.

## Why the order is right

At the beginning of a round the queue contains exactly one row, from left to right. The children are added in the same order, the left one first. So the next row is again complete and in order. A fact that stays true from round to round like this is called an **invariant**. It is the best way to make sure that a loop is correct.

## Looking back at this topic

| Problem | What the row is used for |
| --- | --- |
| [[minimum-depth-of-binary-tree]] | a reason to stop |
| [[same-depth-different-parent]] | something to look into |
| this one | the answer itself |

## Try next

Return the rows from bottom to top. Then return every second row from right to left. Do not change the order in which the children are added.
