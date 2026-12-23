## The 60-second version

**A parser consumes input according to a grammar.** Recursive descent assigns functions to rules, and a cursor tracks which characters have been consumed. Arithmetic precedence separates expressions, terms and factors. Precedence climbing handles operator priorities with a threshold, and an operator stack offers an iterative approach.

An abstract syntax tree stores grouping for later evaluation or traversal. It preserves operator order and child relationships while discarding punctuation that only helped determine grouping. More general context-free grammar membership can use interval dynamic programming when the grammar is in binary form. Balanced bracket strings admit a much simpler stack check.

- Recursive descent: parse a factor, then multiplication terms, then addition/subtraction expressions.
- Precedence climbing: consume operators with sufficient precedence; set the right threshold according to associativity.
- AST: create children before parent and preserve operand order.
- Grammar chart: initialise length-one derivations, try every split of longer intervals.
- Nesting: match each close to the most recent unmatched open.

## Use this when

A problem gives a structured string with nested operators or delimiters. Before scanning its characters, write down what each rule accepts. Explicitly determine whether literals can have multiple digits, whether signs can be unary, which operators exist, how whitespace works and whether the input must be consumed completely.

You need more than a numeric evaluation. An expression tree supports printing postfix notation, repeated evaluation under different variable assignments and computing structural properties. It separates grouping decisions from the operation applied at each node.

A task defines a language using productions and asks if a string belongs to it. If local lookahead determines the production, a direct recursive or stack parser may be efficient. If a substring can have multiple possible derivations, a chart of interval states records those possibilities. Check the grammar form and length bounds before using cubic dynamic programming.

The task asks about nested bracket strings. A stack matches types and preserves the order of unfinished openings. For a single bracket type, a nonnegative running balance ending at zero is enough. For several types, balance alone is insufficient.

## When you're stuck on a problem like this

1. Write the grammar in your own words. Separate the literal forms, unary operators, binary operators, parentheses and any variable names. Invalid symbols and incomplete expressions should have a specified outcome.
2. Decide whether precedence and associativity are standard or task-specific. Higher precedence binds tighter. Equal precedence of left-associative operators groups towards the left. Right association groups towards the right. Unary signs may have different binding rules.
3. Track cursor ownership. Every parser call must consume its own valid portion and leave a documented boundary for its caller. A recursive branch should consume a token before recursing unless its grammar provides another termination argument.
4. Check complete consumption after parsing the start rule. A valid prefix is insufficient if unsupported tokens remain.
5. Bound literal magnitudes and intermediate arithmetic. Even if literals fit a type, their products might not. Use checked or proven-safe arithmetic. Specify the behaviour on overflow.
6. Bound stack depth, especially nested parentheses and chains of unary or right-associative operators. A linear algorithm can still run out of stack space.
7. If building a tree, preserve child order. Append parents after children or choose a correct traversal. Keep stable node indices if a vector may reallocate. If the task asks for an exact postfix form, represent unary operators in a way consistent with its output grammar.
8. For grammar charts, fill shorter intervals first, and initialise one-character derivations from terminal rules. A nonempty binary split needs two shorter nonempty child intervals. Membership means the full interval can be derived from the designated start symbol.

Test a parser with a small expression whose grouping can be calculated by hand. Contrast 2+3*4 with (2+3)*4. Compare 8-3-2 with 8-(3-2). Test unary signs in positions where the grammar expects a factor, then invalid examples such as an unfinished operator or missing bracket. Verify multi-digit literals. These examples isolate precedence, association, syntax and token reading.

When building an AST, write each node index and its children on paper. You should be able to explain the root and trace evaluation from leaves toward it. For a context-free grammar recogniser, draw a substring table for a word of length four and mark terminal categories first. Then identify the split and production that produce the start symbol. This shows why the dependency order is needed.

## Cheat card

| Method | State | Cost |
|---|---|---|
| recursive descent | cursor plus grammar call state | O(L) time |
| precedence climbing | cursor and minimum precedence | O(L) time |
| shunting yard | operand and operator stacks | O(L) time, O(L) space |
| AST | nodes with ordered child indices | O(L) build and evaluation |
| binary grammar chart | interval and nonterminal | O(n^3 R) time, O(n^2 K) space |
| matching brackets | stack of unfinished opening types | O(L) |

For the sample arithmetic grammar, factors include numbers, unary signs and parenthesised expressions. Terms multiply factors. Expressions add or subtract terms from left to right. Precedence climbing uses threshold p+1 for a left-associative binary operator and p for right association. The chart example assumes nonempty binary normal form and a valid start category. The bracket depth function expects only six supported bracket characters.

### Book shelf

[[book:MCS:225|Mathematics for Computer Science, PDF pages 225-239]] develops recursive definitions, structural induction, matched brackets and expressions. [[book:ADM:351|Skiena, PDF pages 351-352]] presents context-free grammar parsing using interval subproblems. [[book:LFC2:76|Looking for a Challenge 2, PDF pages 76-77]] gives an example of a recursively specified expression language. The lessons here use independent examples and avoid solving the book's contest problem. [[book:CP4-1:61|Competitive Programming 4 Book 1, PDF page 61]] is the additional mapped reference.

### Before practice

The four tasks test expression recognition and numeric evaluation, producing postfix order, binary grammar membership and matching bracket depth. Work from the actual grammar and numeric bounds in each statement. Test completed and malformed input separately. For arithmetic, compare against a different grouping method on small expressions. For the simple wrapped-word grammar, compare the general chart result with its special characterization. For bracket strings, check mismatched types and empty strings. Reconstruct the proof for each task before relying on the supplied implementation.


### Practice assignment

#### Task 01: Read the expression

Read one entire line containing an expression. Evaluate it with the grammar from the lesson (+,-,*, unary signs, parentheses and decimal literals). If syntactically invalid, print INVALID.

**Constraints.** Line length <= 2000; literals <= 1000000000 and intermediate magnitudes <= 10^15 for well-formed inputs; spaces permitted. No other operators are valid.

**Output.** Print the integer value, or INVALID.

**Sample input**

```input
2*(3+4)-5

```

**Sample output**

```output
9
```

2*(3+4)-5 gives nine.

<details class="spoiler">
<summary>A hint for task 01</summary>

Use an expression, term and factor parser, checking the final cursor.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
-5

```

```output
-5
```

```input
8-3-2

```

```output
3
```

```input
1+

```

```output
INVALID
```

```input
([)]

```

```output
INVALID
```

</details>

<details class="spoiler">
<summary>Task 02: Postfix grouping</summary>

Read one valid arithmetic expression containing nonnegative decimal literals, binary +,-,* and parentheses. Unary signs are absent. Print its postfix tokens, in left-right-operator order.

**Constraints.** 1 <= line length <= 2000; literals <= 1000000000; whitespace may occur.

**Output.** Print tokens separated by spaces, with each operator as one token.

**Sample input**

```input
4+2*5-3

```

**Sample output**

```output
4 2 5 * + 3 -
```

For 4+2*5-3, the postfix sequence is 4 2 5 * + 3 -.

<details class="spoiler">
<summary>A hint for task 02</summary>

Construct nodes with children before their parent.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
7

```

```output
7
```

```input
8-3-2

```

```output
8 3 - 2 -
```

```input
(2+3)*4

```

```output
2 3 + 4 *
```

```input
12+30

```

```output
12 30 +
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Wrapped word</summary>

Read one line of a and b characters. Decide whether the word belongs to the grammar S->AB or AC; C->SB; A->a; B->b. S is the start symbol. The empty string is invalid.

**Constraints.** 0 <= line length <= 60.

**Output.** Print YES or NO.

**Sample input**

```input
aabb

```

**Sample output**

```output
YES
```

aabb is valid because the inner ab is S and the whole word wraps it with one a and one b.

<details class="spoiler">
<summary>A hint for task 03</summary>

Construct the Boolean interval chart in increasing interval length.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input


```

```output
NO
```

```input
ab

```

```output
YES
```

```input
abab

```

```output
NO
```

```input
aab

```

```output
NO
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Nested depth</summary>

Read a line of parentheses, square brackets and curly braces. Print the maximum number of simultaneously unmatched openings in a valid properly nested string, or -1 if invalid. The empty string is valid with depth zero.

**Constraints.** 0 <= length <= 200000; only the six bracket symbols appear.

**Output.** Print one integer.

**Sample input**

```input
([{}])

```

**Sample output**

```output
3
```

For ([{}]) the maximum depth is three.

<details class="spoiler">
<summary>A hint for task 04</summary>

Keep the opening types on a stack.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input


```

```output
0
```

```input
([)]

```

```output
-1
```

```input
(()())

```

```output
2
```

```input
)(

```

```output
-1
```

</details>

</details>

### Where to return if you get stuck

Task 01: see [[ADH-07.01]].

Task 02: see [[ADH-07.02]] and [[ADH-07.03]].

Task 03: see [[ADH-07.04]].

Task 04: see [[ADH-07.05]].
