---
id: ADH-07.03
title: "Building expression trees"
level: L4
hard: false
prereqs: [ADH-07.02]
cues: ["building expression trees"]
---

> [!story]
> A calculation service receives an expression with a fixed shape but repeatedly substitutes different values for its variables. Recursively parsing the whole text on every evaluation wastes work. Another task asks you to print the expression in postfix notation or find its symbolic structure. Rather than evaluating the text while consuming it, build a tree that records the grouping once.

### The picture

> [!picture] A family tree of operations
> Every arithmetic operation has children representing its operands. Leaves contain numbers or variable names. The root represents the operation performed last. By visiting children before their parent, you obtain all the intermediate values needed to evaluate the whole expression.
>
> | In the situation | In the method |
> |---|---|
> | leaf | number or variable |
> | parent node | operator |
> | left and right children | operands in order |
> | root | whole expression |

![Expression tree for 2+3*4 with plus at root, literal two on the left and multiplication of three and four on the right.](img/03.svg)

### The idea in plain words

An expression tree is a representation of grammatical grouping. Arithmetic operators become internal nodes; literals become leaves. A binary operator has two children, one for each operand. Evaluating a tree means evaluating each child and applying the operator at its parent.

A parse tree may retain every grammatical symbol and punctuation. An abstract syntax tree, often called an AST, keeps only the meaningful structure needed for later processing. Parentheses determine grouping during parsing, but after grouping has been captured by edges, the parentheses themselves need not appear as nodes.

### A tiny example by hand

Consider the expression 2+3*4. Precedence makes multiplication the right child of addition. If we store nodes as a vector and add a parent after its children, the nodes have this order.

| Node index | Kind | Left child | Right child | Value |
|---:|---|---|---|---:|
| 0 | literal 2 | none | none | 2 |
| 1 | literal 3 | none | none | 3 |
| 2 | literal 4 | none | none | 4 |
| 3 | multiply | 1 | 2 | 12 |
| 4 | add | 0 | 3 | 14 |

> [!pause] Which node is the root?
> Look for the operation that combines the complete left and right parts.

Index four. Evaluating the nodes in increasing index order works here because every parent was appended after its children. The node table is a postorder arrangement of the actual tree operations and leaves.

Now add parentheses to form (2+3)*4. The addition becomes the left subtree of multiplication. The root operator changes. Its value is twenty rather than fourteen. Even though the same set of literal values and binary symbols occurs, the tree shape encodes the difference.

### The precise version

Define a node with a kind, a numeric value for literal leaves, and integer indices of children for operation nodes. Store nodes in a vector. When creating a literal, append a leaf and return its index. When constructing a binary operation after parsing its left and right children, append the parent with their indices and return the new parent index.

Our example builder uses the precedence-climbing structure from [[ADH-07.02]]. Instead of combining child values immediately, it combines their node indices. A parenthesised expression returns the root index of its inner expression, so parentheses require no extra node. Unary minus is represented as a binary subtraction from zero. This is appropriate for the example arithmetic contract.

{{code: ADH-07/parse.hpp region=ast}}

The public run method returns the root index, after checking the whole input is consumed. The evaluate method then walks the nodes in insertion order. Literal values are copied directly. For operations, their children's stored values are already available because child indices are smaller than their parent index.

{{code: ADH-07/parse.hpp region=climb}}

Compare the expression routine in the parser and the AST builder. Both choose the same grouping using operator precedence. The evaluator version calls apply when it consumes a binary operator. The AST version calls binary, storing a node rather than calculating its value. The change is small but powerful: the parsing work is separated from the later operation.

### Why it works

The AST builder follows exactly the same grammar and precedence decisions as the evaluator. Prove by induction on the recursive calls and binary combinations that each returned node index is the root of a tree representing precisely the consumed expression.

For a number, the function produces a literal node with the parsed value. It describes the corresponding factor exactly. For a parenthesised expression, the nested parser builds the appropriate tree and returns its root. Consuming parentheses establishes the grouping; the parent expression can refer to that root as one factor.

For unary minus, construct a zero leaf and the original operand subtree, then append the subtraction node 0-operand. This represents the required negation under the sample operator grammar. For a binary operation, the parsed left and right roots represent their respective consumed parts by the induction hypothesis. Appending a node labelled with the current operator and those ordered children represents their combination. The precedence-climbing threshold ensures that the right child contains exactly the higher-binding operations intended by the grammar.

Every new parent is appended after the child-root indices were obtained. Consequently every edge points to an earlier node in the vector. This means no cycle can appear and an evaluation in increasing node index order has both operands already evaluated. By induction on the index, each stored value is the correct value of its subtree. At the root, that value is the value of the entire expression.

A natural recursive evaluation visits the left subtree, then the right subtree, then the current node. The vector iteration is valid because node creation already follows that child-before-parent order. If the tree comes from a different source, its node indices may not have that property. You would need a postorder traversal or a topological ordering rather than assuming numeric index order is correct.

### What it costs

The parser consumes O(L) characters and creates at most a constant number of nodes per token. Each node stores one operator label, one numeric field and two child indices. Thus construction takes O(L) time and O(L) space. The iterative evaluation performs one operation per node, also O(L) time and space for the value array.

A deeply nested expression can still make the recursive parser's call stack too large. The vector evaluation does not use recursive calls, so evaluating a tall tree is safe from that particular stack issue. If parsing must handle arbitrary depth, use an iterative stack-based builder that produces the same node order.

When parsing once and evaluating many times, say q different variable assignments, the total cost is O(L) construction plus O(qL) simple tree evaluation. This still examines all necessary nodes per assignment. If variables appear only in a few parts and many assignments change just one variable, you might maintain affected ancestor values. That introduces a new update contract depending on tree shape and variable occurrences.

Using integer indices rather than raw pointers avoids problems when a vector reallocates. A stored reference to an element can become invalid when later nodes are appended. Indices remain meaningful as long as the vector preserves element order and no node is removed or inserted before them.

### Example problem E1: Convert into postfix

A task asks for postfix notation of an expression rather than its numeric value. Once you have the expression tree, perform a postorder traversal: print the left subtree, then the right subtree, then the operator. A literal is printed directly.

For (7-3)*2, the root multiplication has left child subtraction and right child two. Visit seven, three, minus, two, multiply. The output is 7 3 - 2 *. Postfix evaluation gives four then eight.

If the node vector was built by exactly this left-right-parent order, printing each node in insertion order produces the same traversal. For trees constructed in a different order, use an explicit traversal from the root. Also ensure that inserted helper nodes such as unary minus represented as zero-minus are consistent with the requested postfix grammar. If the task wants a distinct unary operator token, preserve unary nodes instead of changing the representation.

### Example problem E2: Variables and repeated evaluation

Consider the expression (a+3)*b. A parser for variables would add a node type carrying a variable name. The arithmetic tree remains multiplication at the root, addition on the left and variable b on the right. For a=2,b=4, evaluate left child as five and the root as twenty. For a=7,b=1, evaluate the left as ten and root as ten.

The same tree can be reused. The evaluator looks up each variable's current value before applying operation nodes. The parser does not need to know those values. Separate lexical recognition of identifiers from their evaluation semantics.

If the task asks for modular arithmetic, each operation must be interpreted under that modulus. Addition and multiplication have straightforward modular reductions, but division and exponentiation require their own rules and conditions. The abstract tree describes operations; it does not automatically know their correct mathematical model. Avoid reusing an ordinary integer evaluator for a modular expression without changing its operation contract.

### Example problem E3: Structural calculations

An expression tree can answer structural questions as well. To count multiplication nodes, a literal contributes zero, an addition or subtraction contributes its children's counts, and a multiplication contributes one plus both children's counts. This is a recursive definition on the tree. Structural induction proves it correct because every node belongs to exactly one subtree rooted at the current node.

For expression (2*3)+(4*(5+6)), there are two multiplication nodes. Its root is addition, which contributes zero itself. The left multiplication contributes one. The right multiplication contributes one and its child addition contributes zero. The total is two.

Another task might ask for expression depth. A leaf has depth one under a node-count convention. A binary node has depth one plus the maximum of its children's depths. State whether depth counts nodes or edges. A single literal then has depth one or zero respectively. The grammar and tree shape provide a clear foundation for such computations.

### Where the picture breaks

A family tree metaphor may suggest that nodes have many unrelated parents. An ordinary expression tree has one parent for each nonroot occurrence. Repeated identical subexpressions may be represented by distinct nodes. A shared directed acyclic graph is a different representation that needs its own evaluation and traversal rules.

### Mistakes and misconceptions

> [!watch] Making a node for every character
> Brackets only say how to group, and the shape of the tree already shows that. For (2+3)*4 five nodes are enough: three numbers, plus, times. Extra nodes for brackets have no operands, and the evaluator does not know what to do with them.

> [!watch] Swapping the children of a minus
> 7-3 is 4, and 3-7 is -4. If you take the right child from the stack first and store it as the left one, all sums still work and only minus and division fail. Test with a subtraction, never with 2+3 alone.

> [!watch] Evaluating a parent before its children
> In 2+3*4 the plus needs the value of the multiplication. If you go through the vector from the root down, it reads a value that is still empty. In our construction children come first, so a single pass by rising index is right.

> [!watch] Holding a reference while the vector grows
> `Node& root = nodes[k];` followed by `push_back` may move all nodes to a new place in memory. The reference then points to freed memory, and the error appears only for larger inputs. Store the index `k` and look the node up again.

> [!watch] Relying on an order that nobody promised
> The pass by rising index works because **our** parser adds a parent after its children. If the tree is read from a file, or the root is created first, a child may have a larger index. Then evaluate by recursion, or compute a proper order first.

> [!watch] Changing unary representation without checking output
> For `-3 + 2` you store `0 - 3`. The value −1 is right. But if the task wants the postfix form with a sign of its own, such as `3 ~ 2 +`, you print `0 3 - 2 +`, and the judge rejects it. Keep a separate node kind for the sign if the tree itself is printed.

> [!watch] Reading the text again for each assignment
> For an expression with 1,000 characters and 10^5 values of `x`, reading takes 10^8 steps, with string handling in each. Build the tree once. Afterwards only the leaves for `x` get a new value, and one pass over the nodes gives the result.

### Check yourself

What is a leaf in the numeric AST?

<details class="answer">
<summary>No children</summary>

A number. It has no children, and its value is known at once.

</details>

What is the root operator of 2+3*4?

<details class="answer">
<summary>Last operation</summary>

Addition. It is computed last, so it stands at the top, with the multiplication as its right child.

</details>

Why can the taught evaluator walk vector indices in increasing order?

<details class="answer">
<summary>Creation order</summary>

Every parent is added after its children, so it has a larger index. When its turn comes, both values are ready.

</details>

Do parentheses need their own AST node?

<details class="answer">
<summary>Grouping already stored</summary>

Usually not. The parent and child links already show the grouping. You need them only to print the text exactly as it was.

</details>

How do you print postfix from a tree?

<details class="answer">
<summary>Children before parent</summary>

First the left child, then the right one, then the operator. An operator needs both values before it can act.

</details>

What extra node kind supports named values?

<details class="answer">
<summary>Variable leaf</summary>

A node that stores the name. Its value is looked up when the tree is evaluated, so the same tree serves for many assignments.

</details>

### Change one thing

Change 7-3 to 3-7 while leaving the rest of the tree unchanged. The subtraction child indices swap, so the value changes from four to -4. Tree edges carry operand order as well as parent-child relationships.

### Variants and extensions

Expression trees can support constant folding, symbolic differentiation or transformations by applying recursive rules. If identical subexpressions are shared, use a directed acyclic graph and respect dependency order.

### Verified program outputs

The finished program printed the following results. Try one row by hand before you read on.

{{trace: ADH-07/03.trace.md}}

### Quick recap

Build the expression tree using the same grammar that determines evaluation. Append parents after children, preserve operand order, and evaluate or traverse the resulting structure independently of text parsing.
