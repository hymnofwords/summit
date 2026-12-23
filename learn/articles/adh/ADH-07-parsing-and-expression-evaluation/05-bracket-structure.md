---
id: ADH-07.05
title: "Bracket structure"
level: L4
hard: false
prereqs: [ADH-07.04]
cues: ["bracket structure"]
---

> [!story]
> A programming environment must check whether a line of parentheses, square brackets and curly braces is properly nested. The total number of opening and closing characters might be equal, yet the string can still be invalid. For example, ([)] has two opens and two closes, but the closing parenthesis crosses over the unfinished square bracket. The parser needs to remember which opening symbol must close next.

### The picture

> [!picture] Nested lunch boxes
> Open a large box, then a smaller one inside it, then another compartment. You need to close the most recently opened compartment before closing its surroundings. A stack is exactly a record of unfinished boxes, with the newest one on top. Matching each closing symbol means closing the right kind of box.
>
> | In the situation | In the method |
> |---|---|
> | opened box | opening bracket |
> | stack of unfinished boxes | unmatched openings |
> | most recent open compartment | top of stack |
> | closing a box | matching closing bracket and popping |

![A stack keeps unmatched opens; each closing bracket must match the most recently opened kind.](img/05.svg)

### The idea in plain words

Read the string from left to right. Push every opening bracket on a stack. On a closing bracket, the stack must be nonempty and its top must be the matching opening type. Pop that opening. If any mismatch occurs, reject. At the end accept if and only if the stack is empty.

For a single type of parentheses, counting unmatched openings is enough. For multiple bracket types, a count cannot tell which type must close next.

### A tiny example by hand

Check the valid string ([{}]).

| Read symbol | Stack after processing |
|---|---|
| ( | ( |
| [ | ( [ |
| { | ( [ { |
| } | ( [ |
| ] | ( |
| ) | empty |

Maximum stack size is three, which is the maximum nesting depth under our convention. Now consider ([)].

| Read symbol | Stack or result |
|---|---|
| ( | ( |
| [ | ( [ |
| ) | mismatch: top is [ |

> [!pause] Why can't the closing parenthesis match the earlier opening parenthesis farther down?
> Doing so would leave the square bracket open inside a compartment that is already being closed.

Proper nesting forbids these crossing matches. The closing symbol must correspond to the most recent unfinished opening of any type.

### The precise version

The example function accepts only the six supported bracket characters. It stores opening symbols in a vector used as a stack. For a closing character, derive the expected opening type. If it is unsupported, or the stack is empty, or the top is different, return -1. Otherwise pop the top. Track the maximum stack size after a push. If the end has unmatched openings, return -1; otherwise return the maximum nesting depth.

{{code: ADH-07/parse.hpp region=brackets}}

The empty string is valid and has depth zero. The function returns -1 for invalid input, separating validity from a zero nesting depth. If your input contains other text that should be ignored, such as letters within parentheses, adapt the lexical contract explicitly rather than unintentionally treating unsupported characters as closing brackets.

The grammar recogniser from [[ADH-07.04]] illustrates a more general dynamic programming approach.

{{code: ADH-07/parse.hpp region=grammar}}

For balanced bracket recognition, the stack algorithm is far simpler and faster than a general context-free parser. The bracket language has structural rules that are efficiently checked by maintaining the most recent unmatched opening.

### Why it works

Maintain the invariant that after reading a valid prefix, the stack contains exactly its unmatched opening brackets in the order they occurred, with the most recent at the top. Initially the empty prefix has no unmatched brackets, so the invariant holds.

When reading an opening bracket, it creates a new unfinished pair whose close must occur later. Pushing it records exactly this new unmatched opening and preserves order. When reading a closing bracket in a correctly nested string, it must match the most recent unfinished opening. If there is no opening, the close has no possible partner. If the top is of a different type, any attempted match farther down would cross the unfinished pair at the top. Therefore a valid continuation must match the top. Popping a matching type removes precisely the newly completed pair.

If the algorithm reaches the end with an empty stack, every opening was eventually matched with a corresponding later close, and the matching respects last-in-first-out order. This provides a proper noncrossing pairing of all supported bracket characters. Conversely, for any correctly nested string, every closing character has the required most recent matching opening and every opening is eventually closed. Thus the algorithm never incorrectly rejects a valid string and accepts only strings with proper nesting.

The maximum number of unmatched openings at any point equals the number of pairs whose interiors contain that position. This is the nesting depth. Tracking maximum stack size gives the requested depth for a valid string. For an invalid string, a maximum of the partial scan is not the required answer, so return -1.

Balanced strings of one bracket type have a useful numerical characterization. Map an opening parenthesis to +1 and a closing parenthesis to -1. The prefix sum describes the balance of unmatched openings. A valid string requires every prefix balance to be nonnegative, and the final balance to be zero. If a prefix becomes negative, a close has appeared before its matching open could exist. If the final balance is positive, unmatched opens remain. Conversely, when every prefix is nonnegative and the final balance is zero, matching each close to the latest unmatched open always succeeds. For one type there is no additional type condition.

With multiple types the balance rule remains necessary but insufficient. The string ([)] has nonnegative balances 1,2,1,0, yet its nesting types are wrong. The stack preserves the missing type information.

### What it costs

Each character is processed once. An opening is pushed once and popped at most once. The algorithm takes O(L) time for length L and O(L) worst-case storage. A string containing L opening symbols can push L items before it is rejected at the end. A properly nested string with deeply nested pairs has stack size equal to its maximum depth.

For one type, a counter and maximum counter value are sufficient, yielding O(1) extra storage. This works because every unmatched opening has identical type. For several types, the stack is needed to preserve their order. A vector of chars consumes about one byte per stored symbol, excluding allocated capacity overhead. Other representations can pack types into fewer bits but are normally unnecessary.

The same stack mechanism can be used to match positions. Store pairs of opening type and its input index. When a close is read, examine the pair at the top and record a matching index for both endpoints before popping. This produces the entire nesting relation in linear time, provided the input is valid. It is useful when you must extract matching parentheses, find the enclosed region, or build a tree of nested groups.

### Example problem E1: Longest valid parentheses substring

Suppose the problem asks for the length of the longest contiguous valid substring of a string containing only parentheses. Checking validity of every substring is quadratic or worse. A stack of indices gives a linear method.

Start with a stack containing sentinel -1, representing a boundary immediately before the string. Read the string from left to right. For an opening parenthesis, push its index. For a closing parenthesis, pop one index. If the stack becomes empty, push the current closing index as a new boundary. Otherwise the distance from the current index to the stack's top is the length of the longest valid substring ending at this closing character. Update the best length.

For string )()(())), the first close makes index zero the new boundary. The following pair has length two. Later nested and consecutive matching substrings can extend a valid suffix until an unmatched close changes the boundary again.

The invariant differs from full-string validity. The stack now contains indices of unmatched opens and a boundary after the most recent unmatched close. When a closing character successfully matches an opening, the remaining stack top lies immediately before the earliest suffix that can be entirely matched at that endpoint. Subtracting its index gives the valid suffix length. You must not reject the entire string at the first invalid character, because the question asks about a substring.

### Example problem E2: How many balanced strings?

For n pairs of parentheses, the number of valid strings of length 2n is the nth Catalan number. One derivation uses the balance characterization. Every balanced string is either empty or consists of an opening parenthesis, a balanced inner string, its matching close, and a balanced suffix.

If the inner string contains k pairs, the suffix contains n-1-k pairs. Each choice of inner and suffix is independent, and the matching close of the first opening gives a unique decomposition. Thus C(0)=1 and

C(n) = sum over k=0 through n-1 of C(k) C(n-1-k).

For n=3, the recurrence yields C(3)=5. The five valid strings are ((())), (()()), (())(), ()(()), and ()()(). Each has nonnegative prefix balance and final zero.

The same idea leads to dynamic programming for counting bracket strings with additional restrictions, such as fixed characters in some positions. Let dp[pos][balance] count valid prefixes of length pos at a given balance. An allowed opening increases balance; an allowed closing decreases it only if balance is positive. End at balance zero. Complexity is generally O(n^2) for a length-n string and maximum possible balance n, or O(n) space using two rows. If the statement requests a result modulo a number, reduce additions accordingly.

### Example problem E3: Matching nested groups in an expression

For a longer input expression, matching pairs allows you to identify the exact region inside each opening parenthesis. Read the string and push each opening's position. Upon encountering a close, store its pair with the current stack top. For expression (2*(3+4)), the outer open at index zero matches the final close, and the inner open matches its corresponding earlier close.

This mapping can help an evaluator skip groups or a tree constructor record spans. However, valid brackets alone do not establish a valid arithmetic expression. A string such as (+*) has balanced parentheses but invalid operand/operator grammar. The bracket checker establishes only nesting. A full parser must additionally recognise the content allowed between brackets.

When designing a syntax checker, decide how these checks interact. A parser can check matching parentheses while consuming grammar rules, as in [[ADH-07.01]]. A separate preliminary bracket scan might be useful for diagnostics or very large input but it does not replace grammar validation.

### Where the picture breaks

Physical boxes may contain objects that are not boxes. Our bracket-only function rejects unsupported symbols. An arithmetic expression may legally contain numbers and operators between brackets, but its overall syntax needs more than a bracket stack. A valid bracket arrangement is one component of a grammar.

### Mistakes and misconceptions

> [!watch] Comparing only the totals
> `([)]` has two opening and two closing brackets, one pair of each type. The totals agree, but the round bracket closes while the square one is still open. The order matters, so you need the stack.

> [!watch] Popping from an empty stack
> In `)(` the first character closes something that was never opened. `stack.pop()` on an empty stack is undefined in C++ and may crash or go on with garbage. Test `empty()` first and reject.

> [!watch] Popping without comparing the types
> For `(]` the stack is not empty, so a program that only pops accepts it. Compare the closing bracket with the top: `)` needs `(`, `]` needs `[`, `}` needs `{`. A small table or `switch` does it.

> [!watch] Accepting although something is still open
> For `((` no closing bracket ever fails, and the loop ends without a complaint. But two brackets are open. At the end the stack must be empty; otherwise the answer is "invalid".

> [!watch] Mixing up depth and length
> `()()` has four characters, but never more than one open bracket: depth 1. Counting pairs gives 2. The depth is the **largest** size of the stack at any moment, so update a maximum after every push.

> [!watch] Believing that matching brackets make a valid expression
> In `(2+)` the brackets are fine, but the plus has no right operand. The bracket test is only a first check. Whether operators and numbers stand in the right places is decided by a parser.

> [!watch] Rejecting the entire input for a longest-valid-substring task
> For `)()(())` the first bracket is wrong, and the program prints 0. But the question is about the longest valid **piece**, and `()(())` has length 6. After an error, do not stop. Note the bad position as the new start and go on.

### Check yourself

Is the empty bracket string valid?

<details class="answer">
<summary>Empty pairing</summary>

Yes, with depth 0. Nothing is open at the end, and no bracket ever failed.

</details>

Why is )( invalid despite equal totals?

<details class="answer">
<summary>Prefix condition</summary>

The first bracket closes something, but nothing is open yet. After it the balance would be -1.

</details>

Why is ([)] invalid?

<details class="answer">
<summary>Most recent unmatched type</summary>

When `)` arrives, `[` is on top of the stack. The bracket opened last must be closed first.

</details>

What is the depth of ()[{}]?

<details class="answer">
<summary>Track peak stack size</summary>

Two: inside the square brackets the curly pair is open as well.

</details>

What condition suffices for one bracket type?

<details class="answer">
<summary>Prefix balance</summary>

Reading from the left, the balance never drops below 0, and at the end it is exactly 0.

</details>

How do you recover matching positions?

<details class="answer">
<summary>Store indices</summary>

Push the **index** of each opening bracket. When a closing one pops it, both positions are known, so record the pair.

</details>

### Change one thing

Append an extra closing square bracket to valid string ([{}]), obtaining ([{}])]. The stack is empty after the valid prefix, so the final closing square bracket has no partner and the checker returns -1.

### Variants and extensions

Balanced-parentheses problems may ask for minimum insertions, longest valid intervals, counting completions or constructing a string of a given rank. Their invariants build on stack discipline or the nonnegative prefix-balance characterization.

### Verified program outputs

The finished program printed the following results. Try one row by hand before you read on.

{{trace: ADH-07/05.trace.md}}

### Quick recap

Use a stack to match the most recent unfinished opening to each closing type. Accept only when every match succeeds and the stack is empty. Single-type balance is a simpler special case.
