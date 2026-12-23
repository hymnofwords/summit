---
id: DS-03.02
title: "Bracket matching"
level: L2
hard: false
prereqs: [DS-03.01]
cues: ["bracket matching", "balanced brackets", "parentheses check", "valid parentheses", "three kinds of brackets", "match each closer with its opener", "nesting depth", "position of the first mistake", "postfix calculator", "reverse polish notation", "evaluate an expression with a stack", "stack of pending things", "nested structure", "tags must close in order", "partner of a bracket"]
---

### The most recent open thing must close first

A string of brackets is **balanced** when every opening bracket is closed by a bracket of the **same kind**, and the pairs nest properly without crossing. So `([]{})` is balanced, but `([)]` is not: the round bracket `)` arrives while the square one `[` is still open, and a pair is not allowed to cross another.

A program that reads code, a formula, a web page or a data file meets this rule constantly: braces in code, parentheses in a formula, tags in a document. The question is always the same. *Is it well formed, and if not, where does it first go wrong?*

The key observation: **when a closing bracket arrives, it must pair with the most recent opening bracket that is still open.** Not the oldest one, not any one: the newest. That is the definition of a stack's top. So the algorithm writes itself:

1. Read the characters from left to right.
2. When you see an **opener**, push it.
3. When you see a **closer**, look at the top. If the stack is empty, or the top is a different kind, the string is wrong **here**. Otherwise pop it: that pair is done.
4. At the end, the stack must be empty. If openers remain, they were never closed.

Everything takes one pass, and every character is pushed at most once and popped at most once, so the cost is `O(n)`.

The same idea, a stack of "things that are still waiting for something", also evaluates arithmetic written in a form with no brackets at all (postfix notation). This section shows both.

> [!picture]
> **Everyday picture: boxes inside boxes.** You unpack a parcel: inside is a smaller box, inside that an even smaller one. You open them in order, outer to inner, and you must close them in the **opposite** order: the innermost box first, then the middle one, then the outer one. If you try to close the outer lid while the inner box is still open, the lids will not fit. The open boxes are a stack, and the box on top is the one you opened last.
>
> | With the boxes | In the string |
> |---|---|
> | opening a box | an opener `(`, `[` or `{`: push it |
> | the boxes that are open right now | the stack, bottom to top |
> | the innermost open box | the top of the stack |
> | closing a box | a closer: it must match the top |
> | a lid of the wrong shape | a closer of the wrong kind |
> | trying to close a box when none is open | a closer with an empty stack |
> | boxes left open at the end | openers still on the stack |

![Three nested boxes for round, square and curly brackets, next to the stack of open boxes growing to three, and a note that a round closer meeting a square box on top is a failure.](img/nesting.svg)

### The idea in plain words

**Trace** `([)]`. Position 1 is `(`: push. Stack: `(`. Position 2 is `[`: push. Stack: `( [`. Position 3 is `)`: it must match the top, which is `[`. A round closer meets a square opener, so this is where the string goes wrong. We stop and report position 3.

**What exactly do we report?** Different problems ask for different things, so be precise. The demo reports the **length of the shortest prefix that can never be completed to a balanced string**. For `([)]` that is 3: the prefix `([)` has no continuation that balances it, but `([` does. The three cases are:

- A closer arrives and the stack is empty: that position.
- A closer arrives and the top is a different kind: that position.
- The text ends with openers still on the stack: position `n + 1` (one past the end, where a closer is missing).

Notice that the position of the first problem is **not** always the position of the character you might blame. In `(()` the string is fine all the way through, and the problem only shows at the end. In `((]` the mistake is the `]` at position 3, even though you could argue that the first `(` was the real culprit. The stack scan gives a definite, checkable answer, and that is what contests want.

**Why one pass suffices.** Suppose the scan pops a pair `(` and `)`. Everything between them was already matched, because those characters were pushed and popped before the closer arrived (the stack above the `(` was empty when the closer came). So the pair encloses a balanced piece, and we can forget the whole piece. This is the same reasoning that justifies reducing a string by deleting adjacent matching pairs `()`, `[]`, `{}` again and again: a string is balanced exactly when this process deletes everything. The stack scan does that deletion in one pass.

**Storing positions.** A stack of characters is enough to *decide* balance. If you also need to know **which opener pairs with which closer**, push the **position** of each opener instead. When a closer arrives, the popped position is its partner. Record both directions, `partner[closer] = opener` and `partner[opener] = closer`.

**Nesting depth.** The maximum size the stack reaches is the **deepest nesting**. Keep a running maximum of the stack's size after each push.

**More than three kinds.** Nothing changes. Map each closer to its opener (`)` → `(`, `]` → `[`, `}` → `{`, or `</b>` → `<b>`), and compare with the top.

**Postfix expressions.** In everyday arithmetic we write the operator between its numbers (`2 + 6`) and use brackets to say what happens first (`(2 + 6) * 3`). In **postfix** notation (also called reverse Polish notation) the operator comes **after** its two numbers: `2 6 +`. Brackets are never needed: `2 6 + 3 *` means `(2 + 6) * 3 = 24`, while `2 6 3 * +` means `2 + 6 * 3 = 20`.

A stack evaluates it in one pass:

- A **number**: push it.
- An **operator**: pop the top two numbers, apply the operator, and push the result. The number that was popped **first** (the top) is the right operand and the next one is the left operand. For `-` the order matters: `10 4 -` is `10 − 4 = 6`.

At the end the stack holds exactly one value, the answer. The stack holds "values waiting for an operator", exactly as the bracket stack holds "openers waiting for a closer".

### The precise version

The scan that returns 0 for a balanced string, or the position of the first problem:

{{code: DS-03/brackets.cpp region=match-brackets}}

With positions on the stack: the partner of every bracket and the deepest nesting.

{{code: DS-03/brackets.cpp region=partners}}

The postfix calculator, with numbers and the operators `+`, `-` and `*`:

{{code: DS-03/brackets.cpp region=postfix}}

And a second opinion that uses no stack at all, deleting matching pairs until nothing is left to delete:

{{code: DS-03/brackets.cpp region=reduce-check}}

{{trace: DS-03/brackets.trace.md}}

The first table runs six strings through the scan: the balanced ones give 0, `([)]` and `())` and `((]` give 3, `(()` gives 4. The partner line for `{[()()]}` shows that position 0 pairs with 7 and position 2 with 3, and that the deepest nesting is 3. The postfix table lists four expressions with their values. The last line says that the stack scan agreed with the delete-pairs method on 20,000 random strings, and that for every reported position the prefix of that length is dead while the one before it is still alive.

### Example 1 · Reading a trace

Take `{[()()]}` and write the stack after each character.

| char | action | stack (bottom to top) |
|---|---|---|
| `{` | push | `{` |
| `[` | push | `{ [` |
| `(` | push | `{ [ (` |
| `)` | matches top `(`, pop | `{ [` |
| `(` | push | `{ [ (` |
| `)` | matches top `(`, pop | `{ [` |
| `]` | matches top `[`, pop | `{` |
| `}` | matches top `{`, pop | (empty) |

The stack ends empty, so the string is balanced. The deepest it ever got was 3. Now change the sixth character from `)` to `]`: the string is `{[()(]]}`. At the sixth character the top is `(` and the closer is `]`, so the answer is position 6.

### Example 2 · The three ways to fail

| string | what happens | answer |
|---|---|---|
| `())` | the second `)` arrives and the stack is empty | 3 |
| `((]` | `]` arrives while the top is `(` | 3 |
| `(()` | the scan finishes with one `(` left | 4 |

Always handle the three cases separately, and always check the **empty stack** before you look at the top. Looking at the top of an empty stack is the usual crash in this problem ([[DS-03.01]]).

### Example 3 · Evaluating `4 1 2 3 * + 5 - *`

Push 4, then 1, then 2, then 3. The stack is `4 1 2 3`.

- `*`: pop 3 and 2, push `2 * 3 = 6`. Stack: `4 1 6`.
- `+`: pop 6 and 1, push `1 + 6 = 7`. Stack: `4 7`.
- Push 5. Stack: `4 7 5`.
- `-`: pop 5 and 7, push `7 − 5 = 2`. Stack: `4 2`.
- `*`: pop 2 and 4, push `4 * 2 = 8`. Stack: `8`.

The answer is 8. In ordinary notation this is `4 * (1 + 2 * 3 − 5)`. Notice that no bracket and no precedence rule was needed: the order in which the operators appear is the order in which they run.

The same idea turns an ordinary expression into postfix by keeping a second stack of operators that must wait for their right operand. That conversion is a longer exercise, but the thought is the one you already have: a thing that has been opened and must wait is pushed, and it is handled when its partner arrives.

> [!why]
> **Why a stack is exactly right here.** Nesting means that the pair opened last closes first. A structure that always gives back the most recent unfinished item is, by definition, a stack. Any other structure would have to search for the right opener, and a stack finds it in one step. The same shape appears wherever things nest: function calls inside function calls, tags inside tags, sub-expressions inside expressions. Whenever you see "inside" in a statement, ask whether the inside has to finish before the outside can.

### What it costs

| Task | Time | Memory |
|---|---|---|
| check one string of length `n` | `O(n)` | `O(n)` (the stack can hold all openers) |
| partners and depth | `O(n)` | `O(n)` |
| evaluate a postfix expression with `n` tokens | `O(n)` | `O(n)` |
| delete-pairs method (tests only) | `O(n²)` in the worst case | `O(n)` |

Each character is pushed at most once and popped at most once, so the total number of stack operations is at most `2n`. A string of `2·10^5` characters is instant.

Values in the postfix calculator can grow quickly: ten multiplications of numbers near `10^9` overflow even `long long`. If the statement bounds the result, use `long long`; if it does not, read it again.

### Where the picture breaks

- **Boxes come in different sizes, brackets do not.** A real inner box has to be smaller. In a string, `([{` may be written in any order, and all that matters is that the closers come back in the reverse order.
- **You can see all the boxes.** In the picture you can see every box at once. A program sees one character at a time and has to remember the open ones, which is the stack.
- **A box has one lid.** Some formats have optional closers, or closers that close several openers at once (for instance, certain HTML tags). The simple stack rule needs a small extension for such formats.
- **Boxes do not have numbers.** In a formula, an opener might be a function name (`sin(`), and a postfix operator might take one or three operands. The "pop two" rule is a convention of the calculator, not of stacks.
- **A crossed pair has no place in the picture.** You cannot physically cross boxes, so the picture gives no help for "what is the shortest fix?" questions: how many brackets to add or remove to balance a string. That needs a count of unmatched openers and closers, which the same scan can also produce.

### Common mistakes

> [!watch]
> **Looking at the top of an empty stack.** Symptom: a crash on inputs that start with a closer, such as `)(`. Cause: the check `stack.top() != ...` runs on an empty stack. Fix: test `stack.empty()` first, in the same condition, before reading the top.

> [!watch]
> **Forgetting the openers left at the end.** Symptom: `(((` is reported as balanced. Cause: the scan finished without error and the answer was printed without checking the stack. Fix: after the loop, print "balanced" only if the stack is empty.

> [!watch]
> **Using a counter for three kinds of brackets.** Symptom: `([)]` is accepted. Cause: a single counter of "open minus closed" cannot tell kinds apart. Fix: with more than one kind, the stack must remember the kind. (A counter is enough only when there is one kind.)

> [!watch]
> **Matching a closer with the wrong opener.** Symptom: `(]` is accepted. Cause: the closer was compared to any opener, not to the top. Fix: compare with `top` only, and map each closer to its opener in one place.

> [!watch]
> **Swapping the operands of** `-` **or** `/` **in the calculator.** Symptom: `10 4 -` gives −6. Cause: the first value popped was treated as the left operand. Fix: the first pop is the **right** operand, the second pop is the left.

> [!watch]
> **Reporting the wrong position.** Symptom: the answer is off by one, or you report the opener you "feel" is wrong. Cause: a different definition of "first problem" than the statement. Fix: read the definition twice, and compare with the samples, using 1-based or 0-based positions as the statement says.

> [!watch] **Treating every other character as a bracket.** Symptom: `f(a[1])` is reported as wrong. Cause: letters and digits fall into the "closer" branch and are compared with the opener on top. Fix: decide in three steps: an opener is pushed, a closer is checked, everything else is skipped.


### Check yourself

**Counts agree. Do the brackets match?** Read `([)]` from left to right. Each kind opens once and closes once. At which character can you already reject the string?

<details class="answer">
<summary>Show the reasoning</summary>

At the third character, the closing round bracket asks to close an opening round bracket. The most recent unfinished opening is square. Closing anything underneath it would cross the pairs. Compare `([])`, where the square pair finishes first. Identical counts give opposite answers.

</details>

1. **Q1:** Is `{[(])}` balanced? If not, where does the scan stop?

<details class="answer">
<summary>Show answer</summary>

No. Pushes: `{`, `[`, `(`. The fourth character `]` meets the top `(`, which is a different kind. The scan stops at position 4.

</details>

2. **Q2:** What does the scan report for `())(`?

<details class="answer">
<summary>Show answer</summary>

Position 3. After `()` the stack is empty, and the second `)` arrives with nothing to close. The final `(` is never reached.

</details>

3. **Q3:** What is the deepest nesting of `(()(()))`?

<details class="answer">
<summary>Show answer</summary>

3. The stack grows to `(`, `( (`, then shrinks, then grows `( (`, `( ( (`, which is its peak.

</details>

4. **Q4:** Evaluate the postfix expression `5 1 2 + 4 * + 3 -`.

<details class="answer">
<summary>Show answer</summary>

`1 2 +` gives 3, `3 4 *` gives 12, `5 12 +` gives 17, `17 3 -` gives 14.

</details>

5. **Q5:** Why can a single counter handle one kind of bracket but not three?

<details class="answer">
<summary>Show answer</summary>

With one kind, a closer always matches whatever opener is open, so only the number of open ones matters. With three kinds the closer must match the **kind** of the newest open one, and a counter forgets the kinds. A stack remembers them in order.

</details>

### Variants and extensions

- **Minimum fixes.** Count the closers that find an empty stack and the openers left at the end. Those counts say how many brackets are missing in the simplest case.
- **Longest balanced piece.** Keep the positions on the stack, and measure the distance from the new top to the current position after each pop. A stack of positions is the standard tool for this.
- **Nested tags.** Replace each bracket by a tag name and compare names. The structure is unchanged.
- **Infix to postfix.** A second stack of operators, with a rule for precedence, turns ordinary formulas into postfix.
- **Recursion does the same.** A recursive parser uses the call stack instead of an explicit one ([[SRC-04]], [[LNG-16]]).
- **Next uses.** The idea of "pending openers" returns in the nearest-greater problem ([[DS-03.05]]) and in the monotonic stack topic ([[DS-12]]).

### What to practise next

- **Drill 1:** by hand, run the scan on `[({})]`, `[(])` and `{{}`, and write the stack after each character.
- **Drill 2:** write the checker and the delete-pairs check, and compare them on all strings of length up to 8 over the six symbols ([[CON-03.07]]).
- **Drill 3:** extend the postfix calculator with `/` that reports an error on division by zero.

### Quick recap

- A closer must match the **most recent** open opener: that is a stack.
- Push openers. On a closer, check that the stack is not empty and that the top is the right kind, then pop.
- At the end the stack must be empty.
- Three outcomes: balanced, a bad closer at some position, or openers left (position `n + 1`).
- Push positions to learn partners. The largest stack size is the deepest nesting.
- Postfix: push numbers, and on an operator pop two (right operand first), apply it, push the result.
