---
id: ADH-07.02
title: "Precedence climbing or shunting-yard"
level: L4
hard: false
prereqs: [ADH-07.01]
cues: ["precedence climbing or shunting-yard"]
---

> [!story]
> You have a parser for addition, subtraction and multiplication. A new problem adds exponentiation, bitwise operators and custom precedence levels. Adding a separate grammar function for every level may become tedious. You still need a reliable way to decide which operator owns which operand, especially when different operators have the same precedence but different associativity.

### The picture

> [!picture] A conversation with a minimum priority
> Imagine receiving an operand, then deciding which upcoming operations are important enough to attach to it. A caller announces the minimum priority it can claim. A lower-priority operation ends that part of the conversation and is left for an outer caller. Equal-priority decisions depend on the association rule.
>
> | In the situation | In the method |
> |---|---|
> | operation priority | numeric precedence |
> | current conversation's minimum | minimum binding threshold |
> | higher-priority attachment | recursive right-hand parse |
> | operation left for another caller | return with cursor not consumed |

![Precedence climbing accepts an operator only when its precedence is at least the current threshold.](img/02.svg)

### The idea in plain words

Precedence climbing uses one expression function parameterised by a minimum acceptable precedence. Read an atom. While the next operator has a high enough precedence, consume it and recursively parse its right operand at a suitable minimum threshold. Combine that operand with the left value and continue.

For left-associative operators, use the current precedence plus one as the right operand threshold. This prevents the right operand from absorbing another operation of equal precedence. A right-associative operator uses the same precedence as its right threshold.

### A tiny example by hand

Use precedence one for binary plus and minus, and precedence two for multiplication. Parse 8-2*3-1 with the outer minimum one.

| Action | Current left | Next operator | Rule |
|---|---:|---|---|
| outer atom | 8 | minus, p=1 | consume; right minimum 2 |
| right atom | 2 | multiply, p=2 | consume; right minimum 3 |
| nested atom | 3 | minus, p=1 | below threshold 3, return 3 |
| multiplication | 6 | minus, p=1 | below threshold 2, return 6 |
| outer subtraction | 2 | minus, p=1 | consume; right minimum 2 |
| final right atom | 1 | end | return 1 |
| outer subtraction | 1 | end | finish |

> [!pause] Why is the second minus left for the outer call?
> Compare its precedence one against the active right-side minimum two.

It cannot be absorbed by that right operand. Consequently the expression groups as (8-(2*3))-1, which is one. The threshold handles multiplication precedence and left association together.

### The precise version

Assign increasing integer precedence levels to binary operators, with larger numbers binding more tightly. Nonoperator characters, including an end sentinel and closing parentheses, receive precedence -1. A recursive atom parser handles numbers, unary signs and parentheses. Parentheses call the expression parser at its outer threshold again, allowing all binary operators inside.

{{code: ADH-07/parse.hpp region=climb}}

Our operator set uses plus and minus at precedence one and multiplication at precedence two. All are left-associative. Unary signs bind at the atom level, which is tighter than these binary operators. If adding exponentiation to a language, specify how unary minus interacts with it. Mathematical conventions often interpret -2^2 as -(2^2), whereas a grammar that handles unary minus strictly inside atom would group (-2)^2. The intended grammar decides.

{{code: ADH-07/parse.hpp region=lexer}}

The cursor and checked arithmetic helper are shared with recursive descent. Keep those contracts unchanged. The public run requires all non-whitespace input to be consumed. A binary operator following a valid expression without an operand results in a parse error.

### Why it works

Consider the expression routine at a threshold m. Its contract is to consume an atom followed by exactly those binary operations that can bind into this subexpression under the minimum precedence rule, leaving lower-priority operators for its caller.

After consuming the first atom, no binary operator has been attached. If the next symbol is not a supported binary operator, or its precedence p is less than m, the expression is complete at this level. Returning leaves that symbol untouched so the caller can interpret it as a closing bracket, end or lower-precedence operation.

If p>=m, the operator belongs to this subexpression. Consume it and parse the right operand at p+1 for left association. The right parser may consume operations of greater precedence, since those bind more tightly than the chosen operator. It must leave equal- or lower-precedence operations untouched. Thus the right operand contains exactly the portion that should be grouped before applying the selected operator.

After combining left and right, continue the outer loop. If a following operator has equal precedence, it is now attached to the combined left value. This yields left association. If a following operator is below m, the routine returns control to an outer call. Induction on the number of remaining binary operations gives the intended precedence grouping.

For a right-associative operator, the right operand threshold p allows another operator of the same precedence to be consumed. Then a chain a op b op c can become a op (b op c). For exponentiation, 2^3^2 is commonly right-associative and therefore means 2^(3^2)=512. Left association would instead give (2^3)^2=64. Supporting this requires adding the operator and adjusting its association rule, arithmetic bounds and unary interaction. The example parser does not implement that operator.

Each successful parse step consumes an atom or an operator and its operand. Parenthesised recursion consumes the opening bracket before entering another expression and requires the closing one. Invalid input rejects when a necessary atom is missing or extra characters remain. Thus parsing terminates for a finite valid input within stack limits.

### Alternative method: Shunting yard

Another way to implement precedence is to maintain an explicit operator stack and an output sequence in postfix order, also called reverse Polish notation. An operand is emitted immediately. When a binary operator arrives, reduce operators already on the stack that should bind before it. For left association, reduce higher or equal precedence. For right association, reduce strictly higher precedence. Then push the new operator.

An opening parenthesis acts as a barrier: operators before it cannot be popped in response to operators inside. At a closing parenthesis, reduce operators until the matching opener, then discard that opener. Once the input ends, reduce remaining operators and ensure no parentheses remain.

For a numeric evaluation, the output sequence can be replaced by a value stack. Each operator reduction pops its operands in the correct order, computes their result and pushes it back. For binary subtraction, the first popped value is the right operand and the second is the left operand. Swapping them changes the result.

The independent oracle in the project uses a stack-based evaluator, while the candidate also uses precedence climbing. Comparing the two provides a differential test of grouping and association.

{{code: ADH-07/brute.cpp}}

The code's numeric bounds are those of the small generated test domain. It is a test oracle rather than a general large-number evaluator.

### What it costs

Both precedence climbing and shunting yard take O(L) time for L input characters or O(T) for T tokens after tokenisation. Each operator is consumed once. For shunting yard, each operator is pushed and popped at most once. The value/output stack also grows at most linearly.

Precedence climbing's recursive depth depends on parentheses, unary chains, and operator association. With a fixed small number of precedence levels and left-associative binary operators, the threshold chain increases through at most that many levels before unwinding. Right-associative chains may grow deeper when the same threshold repeats. A stack-based implementation avoids the machine call-stack limitation by using explicitly allocated vectors.

If your task permits expressions of hundreds of thousands of tokens, check the nesting bound and arithmetic range before choosing recursion. Converting infix to postfix may require storing the entire output; evaluating directly with two stacks can avoid an additional full sequence when the final answer is only a value.

### Example problem E1: Convert and evaluate

Expression 4+2*5-3 is read by shunting yard. Emit 4. Push plus. Emit 2. Push multiplication because it has higher precedence than plus. Emit 5. The incoming minus has precedence one; pop multiplication first, then plus because plus has equal precedence and is left-associative. Emit both operations, then push minus. Emit 3 and pop minus at the end.

The postfix sequence is 4 2 5 * + 3 -. Evaluating it: push four, two, five. Multiply two and five to get ten. Add four and ten to get fourteen. Push three and subtract it from fourteen to give eleven.

The precedence-climbing parser yields the same grouping: (4+(2*5))-3. Use that expression tree or a hand trace as an independent check. Notice that postfix token spacing is necessary when operands have multiple decimal digits.

### Example problem E2: A custom operator order

A contest statement defines two binary operators, plus and times, but gives plus higher precedence than times. The input 2+3*4 then groups as (2+3)*4, yielding twenty. In precedence climbing, assign plus a higher number than times. In shunting yard, use the same custom ordering in its reduction rule.

The top-level syntax may remain identical, but the grammar's meaning changes because the grouping changes. Check whether the statement also defines left or right association for repeated operators. A familiar mathematical glyph does not force ordinary mathematical precedence in a custom problem.

For a parser that supports unary negatives, consider expressions such as -3*2, 2*-3 and 2--3. In the last expression, the first minus is binary because it follows a completed operand. The second minus is unary because it occurs where another operand is expected. A stack parser may need an explicit state that tracks whether an atom is expected. The recursive atom function handles that distinction through its call position.

### Where the picture breaks

Conversation priority is only a metaphor. Associativity is a precise grouping rule, and the right operand's threshold determines it. A numeric precedence table alone does not specify unary interpretation, token boundaries or legal operators.

### Mistakes and misconceptions

> [!watch] Using the same threshold for a left-associative operator
> 8-3-2 becomes 8-(3-2) instead of (8-3)-2.

> [!watch] Using `p + 1` for an operator that groups from the right
> For 2^3^2 the threshold `p + 1` stops the right side after 3. You get `(2^3)^2 = 64`. The usual reading is `2^(3^2) = 512`. For such operators pass `p`, so that an equal operator still belongs to the right side.

> [!watch] Treating brackets as an operator with a high rank
> In 2*(3+4) an opening bracket on the stack would be popped by the plus, or it would pop the multiplication. The grouping is lost. An opening bracket is a **border**: nothing below it may be touched until the closing one arrives.

> [!watch] Taking the operands in the wrong order
> For 7-3 the stack holds 7 and, on top, 3. The first pop gives the **right** operand. If you compute first minus second, you get -4. Pop right, then left, and compute left minus right. Sums and products hide this mistake.

> [!watch] Not telling the two minus signs apart
> In 2*-3 the minus follows an operator, so it is a sign, not a subtraction. Treated as a subtraction, it finds only one operand and fails. A minus is a sign at the start, after an operator, and after an opening bracket.

> [!watch] Assuming the usual ranks
> Some statements define their own rules, such as "plus binds more tightly than times". Then 2*3+4 is `2 * 7 = 14`, not 10. Put ranks and directions into a table, and fill it from the statement instead of from memory.

> [!watch] Accepting leftovers
> For `2+` or `(2` some operator or bracket is still on the stack at the end. If you only print the top number, the faulty input gives 2. At the end there must be exactly one value, no operator and no bracket.

### Check yourself

What threshold is used for a left-associative operator of precedence p?

<details class="answer">
<summary>Prevent equal binding on the right</summary>

`p + 1`. Then an operator of the same rank ends the right side, and the grouping goes to the left.

</details>

For a right-associative exponent operator, which threshold?

<details class="answer">
<summary>Permit equal binding</summary>

`p` itself, because an operator of the same rank must still go into the right operand: `2^3^2` means `2^(3^2)`.

</details>

Why does multiplication bind before addition in the example?

<details class="answer">
<summary>Precedence threshold</summary>

While the right side of `+` is being read, `*` has a high enough rank to go on there. So the product is finished first.

</details>

What stops an expression inside parentheses?

<details class="answer">
<summary>Closing symbol</summary>

The closing parenthesis is not a binary operator, so the inner call returns.

</details>

When does shunting yard pop equal-precedence operators?

<details class="answer">
<summary>Association rule</summary>

When the incoming operator groups from the left. The older one must then be computed first, as in 8-3-2.

</details>

What is the stack-parser time complexity?

<details class="answer">
<summary>Each token processed once</summary>

`O(T)` for `T` tokens. Each token is pushed at most once and popped at most once.

</details>

### Change one thing

Change 8-2*3-1 to 8-(2*3-1). The parentheses make the right operand contain the second minus, giving 8-(6-1)=3 rather than one.

### Variants and extensions

Precedence climbing can build an expression tree instead of evaluating immediately. Other parser designs use related binding-power ideas. For arbitrary context-free grammars, one-dimensional operator precedence alone may be insufficient; chart-style dynamic programming is covered in [[ADH-07.04]].

### Verified program outputs

The finished program printed the following results. Try one row by hand before you read on.

{{trace: ADH-07/02.trace.md}}

### Quick recap

A precedence threshold tells a recursive expression call which operators it may consume. For left association, recurse on the right at p+1; for right association use p. Shunting yard applies the same binding rules with explicit stacks.
