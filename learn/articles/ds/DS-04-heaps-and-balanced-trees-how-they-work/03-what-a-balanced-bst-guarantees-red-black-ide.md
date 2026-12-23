---
id: DS-04.03
title: "What a balanced BST guarantees (red-black idea)"
level: L3
hard: false
prereqs: [DS-04.02]
cues: ["binary search tree", "BST", "balanced tree", "tree height", "rotation", "AVL tree", "red-black tree", "self-balancing", "sorted insertion degenerates", "height O(log n)", "in-order traversal sorted", "predecessor successor", "BST delete three cases", "std::set implementation", "why not a plain BST"]
---

> [!story] The mobile that hangs crooked
> A florist makes hanging mobiles for a shop window. Each arm has a small tag with a number. The rule of the shop: on every arm, the tags on the **left** side are smaller, and the tags on the **right** side are larger. A customer who asks "is tag 42 on this mobile?" starts at the top arm, looks at its tag, and goes left or right. One look per arm. A well-made mobile with 1,000 tags has about ten arms from top to bottom, so ten looks find any tag.
>
> One day an apprentice hangs the tags in **sorted** order, 1, 2, 3, and so on, always adding to the right. Every arm has one child on the right and nothing on the left. The mobile is one long chain, and finding tag 1,000 takes a thousand looks. The tags obey the rule, and the mobile is useless. The florist's fix is to turn arms around, so that the heavy side goes up and the light side goes down, without changing which tag is left or right of which. That turning is a **rotation**, and a tree that does it automatically is a **balanced** search tree.

Section [[DS-04.04]] explains why `std::set` and `std::map` are fast. The answer is in this section: they are search trees that **never** let themselves hang crooked. Here you will see what the plain tree looks like, why it can fail, what a rotation does, and what guarantees the two common balancing schemes (AVL and red-black) give. You will not implement a red-black tree. Contests use `std::set` for that. You should know the shape of the argument, because it tells you what `set` costs and what it cannot do.

### The picture: a mobile of tagged arms

> [!picture] A mobile that keeps itself level
> Each arm carries one tag. Everything on its left side is smaller, everything on its right side is larger. To search, you walk down from the top and at each arm go to the side that must hold your number. The **height** of the mobile (the number of arms on its longest path) is the worst number of looks. A balancing rule keeps the left and right sides of each arm nearly the same height. When an insertion tips one side too far, a rotation lifts the heavy child to the arm's place and hangs the old arm under it, on the lighter side.
>
> | In the shop | In C++ |
> |---|---|
> | one arm with a tag | a node with a key and two child links |
> | smaller tags on the left, larger on the right | the search-tree rule |
> | the top arm | the root |
> | looks needed to find a tag | the depth of that node, plus one |
> | the longest chain of arms | the height of the tree |
> | adding a tag to the lowest free arm | a plain BST insert |
> | turning arms to level the mobile | a rotation, a few link changes |
> | an apprentice adding tags in sorted order | the worst input for a plain tree |

![Left, the keys 1 to 7 hang as a chain of height seven. Right, the same keys form a balanced tree with 4 on top and height three. An arrow labelled rotations points from the chain to the balanced tree.](img/mobile.svg)

### The idea in plain words

**A binary search tree (BST)** is a binary tree with one rule at every node `v`: all keys in the left subtree of `v` are smaller than `key[v]`, and all keys in the right subtree are larger. (Take distinct keys for now.)

- **Search** for `x`: start at the root. If `x` equals the key, stop. If `x` is smaller, go left, otherwise right. If you reach an empty place, `x` is absent.
- **Insert** `x`: search for it, and hang a new node at the empty place where the search ended.
- **In-order walk** (left subtree, the node, right subtree) visits the keys in **sorted order**. This is why a BST is an ordered set: you get the smallest key by going left as far as possible, the largest by going right, and the neighbours of a key from nearby nodes.
- **Delete** a node with no children: unlink it. With one child: replace it by that child. With two children: find its **successor** (the smallest key in its right subtree, reached by going right once and then left as far as possible), copy the successor's key into the node, and delete the successor from the right subtree, which has at most one child. [[book:ADM:101|(Skiena §3.4)]] and [[book:CLRS:429|(CLRS §12.3)]] work through the three cases.

All four operations cost `O(h)`, where `h` is the height. The question is how large `h` can be.

- If the keys arrive in **random order**, the expected height is `O(log n)`. [[book:ADM:101|(Skiena §3.4.2)]] explains this with the quicksort argument: the first key splits the rest like a random pivot.
- If the keys arrive **sorted**, every new key goes to the right end. The tree is a chain with height `n`, and every operation costs `O(n)`.

An adversary, or a plain test with a sorted input, hits the second case. So a tree that you trust must repair itself.

**A rotation** is the repair move. Look at a node `x` whose right child is `y`. A **left rotation at** `x` makes `y` the root of this part, `x` becomes `y`'s left child, and the old left subtree of `y` becomes the right subtree of `x`. Three links change. The in-order sequence stays exactly the same: `x`, then what was between `x` and `y`, then `y`. A right rotation is the mirror image. Rotations are `O(1)`, they keep the search-tree rule, and they change heights.

**Balanced trees** run a few extra rules that keep the height small, and use rotations to restore the rules after each insert and delete.

- **AVL tree.** Every node's two subtrees differ in height by at most 1. After an insert, walk back up to the root, and wherever the difference becomes 2, apply one or two rotations. The height is at most about `1.44 log2 n`.
- **Red-black tree.** Every node is red or black, with these rules: the root is black, a red node has only black children, and every path from a node down to an empty place has the same number of black nodes [[book:CLRS:442|(CLRS §13.1)]]. These rules mean that the longest path is at most twice the shortest, and give a height of at most `2 log2(n + 1)`. An insert recolours and rotates at most `O(log n)` times, and with only `O(1)` rotations. The implementations of `std::set` and `std::map` in common libraries are red-black trees, though the standard does not name the structure. It only requires the `O(log n)` costs.

Both schemes make a promise in one line: **height is** `O(log n)` **whatever the input order.**

### A tiny example by hand

Insert the keys 1, 2, 3 in this order into a plain tree. The key 1 is the root, 2 goes to its right, 3 goes to the right of 2. Height 3. Now rotate left at the root. The old right child, 2, becomes the root. The key 1 hangs on its left and 3 stays on its right. Height 2, and the in-order walk still reads 1, 2, 3.

{{trace: DS-04/rotation.trace.md}}

Each row prints the tree as `key(left,right)`, with a dot for an empty place. The first row is the chain `1(.,2(.,3))`. After the left rotation the tree is `2(1,3)`, which is perfectly level. The last row rotates right at the new root and returns to the chain: a rotation is reversible and it never changes the order.

Now see the effect on 15 keys inserted in five different orders, with and without balancing.

{{trace: DS-04/bst-shapes.trace.md}}

Sorted or reversed input gives the worst possible plain tree (height 15) and an AVL tree of height 4, which is the minimum possible for 15 keys. The "zigzag" order (1, 15, 2, 14, ...) is also bad for a plain tree, and AVL gives height 5. Inserting the middle key first gives the perfect plain tree (height 4), and AVL does not change anything. A "mixed" order gives height 5 in both trees.

### The precise version

**A plain tree in arrays.** Nodes are numbered in the order they are created. `-1` means "no child".

{{code: DS-04/snippets.cpp region=bst-insert}}

`bstInsert` creates the node, walks down from the root by the search rule, and links the new node into the first empty place. It returns the root, so the caller can keep one variable `root` that starts at `-1`. The reference `next` points at the link to change, so one expression serves for both sides.

**Height and in-order.**

{{code: DS-04/snippets.cpp region=bst-height}}

The height counts nodes, so an empty tree has height 0 and a single node has height 1. The `inorder` function appends the keys to a vector: left subtree, the node, right subtree. The result is sorted whenever the tree obeys the rule.

**Rotations.**

{{code: DS-04/snippets.cpp region=bst-rotate}}

`rotateLeft(t, x)` returns the new root of the subtree, which is the old right child `y`. The caller must store it in the place that used to point to `x`.

**An AVL tree.** This is the shortest complete balanced tree you can write in a contest.

{{code: DS-04/snippets.cpp region=avl-insert}}

Every node stores its height `h`. After inserting below `v`, the function updates `h[v]` and computes the balance `height(left) − height(right)`. A balance of +2 means the left side is too tall. If the left child leans to the right (the "left-right" case), rotate it left first so that the tall part is on the outside, and then rotate `v` right. The mirror image handles −2. Each insert does at most two rotations, and the function returns the new root of the subtree, which keeps the parent's link correct.

**How tall can an AVL tree be?** Ask the opposite question: what is the **fewest** nodes an AVL tree of height `h` can have? Its root has one subtree of height `h − 1`, and the other of height `h − 2` (the smallest allowed), so `N(h) = N(h − 1) + N(h − 2) + 1`. That is a Fibonacci recurrence.

{{code: DS-04/snippets.cpp region=avl-bound}}

The first values are 1, 2, 4, 7, 12, 20 for heights 1 to 6. They grow by a factor of about 1.618 per level, so `N(h)` is about `1.618^h`, and the height is at most about `log(n) / log(1.618) ≈ 1.44 log2 n`. Neither of the two schemes needs a clever proof to be believed: the minimum number of nodes grows exponentially with the height, so the height grows only logarithmically with the number of nodes. For red-black trees, [[book:CLRS:442|CLRS Lemma 13.1]] runs the same idea with black-heights and gets `2 log2(n + 1)`.

### Why it works

**The search rule survives a rotation.** Look at `x` with right child `y`. Before the rotation, the keys in order are: left subtree of `x`, `x`, left subtree of `y`, `y`, right subtree of `y`. After the rotation, `y` is on top with `x` as its left child. The left subtree of `x` is still left of `x`. The old left subtree of `y` now sits at the right of `x`, which is correct: these keys are larger than `x` and smaller than `y`. The right subtree of `y` is still right of `y`. So the in-order sequence is unchanged, so every node still has smaller keys on its left and larger keys on its right [[book:CLRS:447|(CLRS §13.2)]].

**Why one or two rotations fix an AVL insert.** Suppose after an insert the node `v` has balance +2. The left child `c` is tall. If `c` leans to the left (or is even), one right rotation at `v` makes `c` the root, with `v` as its right child, and the heights are right again. If `c` leans to the right, a right rotation would hand the problem to the other side, so `c` is first rotated left, and then `v` rotated right. A case analysis shows that the height of the subtree is the same as before the insert, so nothing above needs to change.

**Why a plain tree can be so bad and a balanced tree cannot.** The cost of a search is the depth of the node. A plain tree has no rule about depth at all. A balanced tree has the rule "the height is at most `c · log2 n`", which holds at all times because every insert that breaks the rule is repaired with rotations before it returns.

**Check on the tiny example.** The 15 keys in sorted order have a plain height of 15. The AVL minimum for 15 nodes: `N(4) = 7` and `N(5) = 12` and `N(6) = 20`. An AVL tree of 15 nodes cannot have height 6 (it would need 20 nodes) and can have height 5 (12 is enough, 15 is more than 12). The trace shows height 4 for sorted input and 5 for the zigzag, both within the bound.

### What it costs

| Structure | search | insert | delete | height | ordered walk |
|---|---|---|---|---|---|
| plain BST, random order | `O(log n)` expected | `O(log n)` expected | `O(log n)` expected | a small multiple of `log2 n` | yes |
| plain BST, sorted input | `O(n)` | `O(n)` | `O(n)` | `n` | yes |
| AVL tree | `O(log n)` | `O(log n)` | `O(log n)` | at most `1.44 log2 n` | yes |
| red-black tree (`std::set`) | `O(log n)` | `O(log n)` | `O(log n)` | at most `2 log2(n + 1)` | yes |
| sorted array | `O(log n)` | `O(n)` | `O(n)` | not a tree | yes |
| hash table | `O(1)` expected | `O(1)` expected | `O(1)` expected | no | no |

A test measured the three cases.

{{code: DS-04/bst-height.run.md}}

Sorted keys 1 to 3,000 gave a chain of height 3,000. A hundred thousand random keys gave height 40, about `2.4 log2 n`: a little higher than the best possible 17 but still small. The same 100,000 keys inserted in sorted order into the AVL tree gave height 17, the tight bound. The numbers used a fixed seed and are the same on every run.

### Example problem E1: the shape of an unbalanced tree

> **Problem.** `n` distinct integers are inserted, in the given order, into an ordinary binary search tree with no balancing. Print the **height** of the final tree (counted in nodes: a single node has height 1) and the **sum of the depths** of all nodes (the root has depth 0).
>
> Limits: n up to 2·10^5, keys between −10^9 and 10^9, all different.

A chain makes the height 2·10^5 and the answer for the sum of depths `n(n − 1)/2 ≈ 2·10^10`, which needs `long long`. Building the real tree costs `O(n · h)`, which is `O(n²)` for sorted input: too slow. The plan below avoids building the tree.

**Plan.**
1. The **depth of a new key** is one more than the deeper of its **predecessor** and **successor** among the keys already inserted. (When there is only one of them, use that one. With neither, the key is the root at depth 0.)
2. Keep a `map<int, int>` from key to depth. For each new key `x`, `lower_bound(x)` gives the successor, and the element before it is the predecessor. The depth of `x` is the maximum of their depths plus 1.
3. Keep a running maximum of the depth plus 1 (the height), and a running sum of the depths.

Why the rule holds: when `x` is inserted, the search path from the root ends at an empty place. The node above that place is either `x`'s predecessor or its successor. Whichever of the two was inserted **later** is the deeper one, and the new key becomes its child, while the other lies higher on the same path. So the new depth is the greater of the two depths plus one.

The teaching version builds the tree in arrays and counts the depth during the walk. It is correct but `O(n · h)`, so it is only meant for small inputs, and the contest version below is the one you would submit.

{{code: DS-04/treeheight.teach.cpp region=solve}}

`insert` returns the depth of the new node. The function `shape` collects the largest depth plus one as the height, and the sum of the depths in a `long long`.

The program was checked against a brute-force program that builds pointer nodes, then walks the tree recursively to measure the height and the depths, on 1,000 random small inputs and 6 hand-made ones. The random inputs have 1 to 12 distinct keys in four kinds: increasing, decreasing, shuffled, and shuffled with large spread-out values. The hand-made ones cover a single key, `1 2 3`, `3 2 1`, `2 1 3`, a perfect seven-key order `4 2 6 1 3 5 7`, and five keys including ±10^9.

**Cost.** Teaching version: `O(n · h)`, up to `O(n²)`. Contest version below: `O(n log n)`.

**Contest version.** One `map` and the neighbour rule.

{{code: DS-04/treeheight.contest.cpp region=snippet}}

`lower_bound(x)` points to the successor, `prev(it)` to the predecessor (if `it` is not `begin()`). Starting from `d = -1`, taking the maximum with whichever neighbours exist and adding one gives 0 for the first key. It passed the same tests.

### Where the picture breaks

- **A mobile can be touched.** A real florist sees the whole mobile and turns an arm by hand. A tree must decide by local information, which is why the balancing rules are about heights or colours stored in each node.
- **A mobile keeps its tags.** Rotations never change the order, but they do change which node is where. Any pointer or iterator to a node stays valid in `std::set`, because rotations only relink nodes and do not move the keys. A hand-made array tree, such as the one above, can keep its indices valid in the same way.
- **Balanced does not mean perfect.** The red-black tree can be taller than a perfect tree by a factor of up to 2. The guarantee is the logarithm, not the best constant.
- **Searching is not the only job.** A hash table finds keys faster on average, but it has no order. A balanced tree answers "the next larger key", "how many keys are smaller" (with extra bookkeeping), and a sorted walk. These are exactly the things heaps and hash tables cannot do.

### Mistakes and misconceptions

> [!watch] Thinking a BST is always fast
> A plain binary search tree is fast only for random order. Sorted, nearly sorted, or adversarial input gives a chain. Tests for tree problems often include a sorted input on purpose.

> [!watch] Counting height in edges in one place and nodes in another
> A single node has height 0 if you count edges and 1 if you count nodes. Read the statement, pick one, and use it everywhere. The code above counts nodes.

> [!watch] Believing a rotation changes the order
> It does not. If your rotation code reorders in-order output, one of the three links is wrong. A test with `inorder` before and after catches this at once.

> [!watch] Using a recursive search or insert on a chain
> A recursive function on a chain of 2·10^5 nodes uses 2·10^5 stack frames and may crash. Contest compilers have a limited stack on some judges. Loop instead of recursing, or balance the tree.

> [!watch] Forgetting that the sum of depths needs long long
> For a chain of 2·10^5 nodes, the sum is about 2·10^10, which does not fit in `int`.

> [!watch] Assuming set and map are plain BSTs
> Sorted input can turn a plain search tree into a chain. A balanced `set` keeps logarithmic search and insertion bounds. For strictly increasing keys, each new key belongs immediately before `s.end()`, so a correct end hint gives amortised constant insertion time. The same hint loses that guarantee for arbitrary input order.

> [!watch] Thinking AVL and red-black are interchangeable in cost
> Both are `O(log n)`. AVL trees are a little shorter, so searches are a little faster. Red-black trees do fewer rotations on updates. For `std::set` you do not choose.

### Check yourself

**1. Predict.**
Insert 5, 2, 8, 1, 3 into a plain BST. What is the height (in nodes), and what is the in-order sequence?

<details class="answer">
<summary>Show answer</summary>

The height is 3 nodes, or 2 edges. The root is 5. Its left subtree is rooted at 2 with children 1 and 3, and its right child is 8. Visiting left subtree, root, then right subtree gives `1 2 3 5 8`.

</details>

**2. Find the bug.**
A left rotation at `x` is coded as `y = x.right; x.right = y.right; y.left = x;`. What is wrong?

<details class="answer">
<summary>Show answer</summary>

It should be `x.right = y.left;`. As written, the old left subtree of `y` is lost and `y`'s right subtree is shared by both nodes.

</details>

**3. Worst input.**
You insert the keys `1, 2, ..., 10^5` into a plain BST. What is the height, and how many steps do all the inserts take, roughly?

<details class="answer">
<summary>Show answer</summary>

The height is 10^5, and the inserts take about `n²/2 = 5·10^9` steps, which is too slow. A `std::set` takes about `n log2 n ≈ 1.7·10^6`.

</details>

**4. How tall at most?**
What is the largest height an AVL tree with 1,000 nodes can have? Use `N(h)` = 1, 2, 4, 7, 12, 20, 33, 54, 88, 143, 232, 376, 609, 986, 1596.

<details class="answer">
<summary>Show answer</summary>

Height 14: `N(14) = 986 ≤ 1000` and `N(15) = 1596 > 1000`. (This agrees with the bound `1.44 log2 1000 ≈ 14.4`. The function `avlMaxHeight` in the snippet does this search.)

</details>

**5. Neighbour rule.**
Keys 50, 30, 70 are in a plain tree. You insert 60. What is its depth, and which two keys decide it?

<details class="answer">
<summary>Show answer</summary>

Predecessor 50 (depth 0) and successor 70 (depth 1): the depth is `max(0, 1) + 1 = 2`. Indeed 60 goes right of 50, then left of 70.

</details>

**6. Which structure?**
You need the smallest key, deletion of any key, and the next larger key of a given key, all in `O(log n)`. Heap, hash table, or balanced tree?

<details class="answer">
<summary>Show answer</summary>

A balanced tree (`std::set`). A heap cannot delete or find an arbitrary key, and a hash table has no order.

</details>

### Variants and extensions

- **Treaps** give balance with random priorities instead of colours or heights, and are easy to extend ([[DS-15]]).
- **Order-statistic trees** keep the subtree size in each node, so the `k`-th smallest and the rank of a key take `O(log n)` ([[DS-04.04]]).
- **B-trees** have many keys per node and are used for disk storage. The same ordering idea, a different shape.
- **Splay trees** rotate the accessed node to the root and give good amortised bounds without storing balance data.
- **Skip lists** reach the same costs with layered linked lists and random coin flips.

### What to practise next

- **Drill 1:** insert `10 20 30 40 50 25` into an AVL tree by hand, and write the tree after each rotation.
- **Drill 2:** write `bstInsert` and `inorder`, insert 20 random keys, and check that `inorder` is sorted. Then insert them sorted and print the height.
- **Drill 3:** add a delete function using the successor rule, and test it by comparing with `std::set` on 1,000 random operations.

### Quick recap

- A BST keeps smaller keys left and larger keys right. An in-order walk is sorted. Operations cost `O(height)`.
- The height can be `n` for sorted input, and `O(log n)` on average for random input.
- A rotation changes the shape in `O(1)` and keeps the order.
- AVL trees (height difference at most 1) and red-black trees (colour rules) keep the height at `O(log n)` for any input order, at most `1.44 log2 n` and `2 log2(n + 1)`.
- `std::set` and `std::map` are balanced, usually red-black, so they cost `O(log n)` per operation whatever the input.
- Without balancing, count heights with a `map` and the neighbour rule.
