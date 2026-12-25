---
id: ADH-07.01
title: "Recursive descent"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["recursive descent"]
---

> [!story]
> A problem gives you a line such as 2*(3+4)-5 and asks for its integer value. You cannot read it as one number. Performing every operator as soon as you encounter it is wrong because multiplication and parentheses change the grouping. A parser reads characters according to a grammar and constructs the correct operations.

### The picture

> [!picture] Nested containers in a packing room
> A shipping label may describe one box, or a larger box containing other boxes. A worker uses a rule for each kind of container. When the compartment holds another description, the worker follows the same rules recursively. At the end of a compartment, control returns to the surrounding container.
>
> | In the situation | In the method |
> |---|---|
> | description on a label | input expression |
> | container boundary | parentheses |
> | current position | cursor |
> | rule for a container | parser function |

![An expression consists of terms and factors, with a recursive call inside parentheses.](img/01.svg)

### The idea in plain words

Recursive descent gives a function to each grammatical level of the input. For arithmetic expressions containing addition, subtraction and multiplication, use expression for addition and subtraction, term for multiplication, and factor for numbers, unary signs or parenthesised expressions.

Each function consumes the part of the input described by its rule. It returns a result and leaves the cursor at the next character that belongs to its caller. The caller decides when to finish or consume more.

### A tiny example by hand

Take the description 2*(3+4)-5. The outer expression begins with a term. Its first factor is literal two. It sees multiplication and requests another factor. That factor starts with a parenthesis; consume it and recursively parse an expression inside.

| Step | Consumed part | Result |
|---|---|---:|
| outer factor | 2 | 2 |
| inner first term | 3 | 3 |
| inner next term | 4 | 4 |
| inner expression | 3+4 | 7 |
| outer term | 2*(3+4) | 14 |
| outer final term | 5 | 5 |
| outer expression | 2*(3+4)-5 | 9 |

> [!pause] Why does the inner expression stop before the closing parenthesis?
> Its loop handles only plus and minus operators. A closing parenthesis belongs to the factor parser that requested the inner expression.

The factor expects a closing bracket and consumes it. If it is absent, the input is invalid. This division of responsibilities prevents an inner expression from swallowing the rest of the outer expression.

### The precise version

Our example grammar accepts decimal nonnegative integer literals, whitespace, binary plus, minus and multiplication, unary plus and minus, and parentheses. It does not support division or exponentiation. Every literal must fit as a nonnegative signed 64-bit integer, and every intermediate result must fit signed 64-bit. The permitted input length and nesting must also fit the available memory and stack.

Separate character reading into a cursor structure. Peek skips whitespace and reports the next character, or a zero sentinel at the end of the line. Take consumes a particular character only if it matches. Number consumes a maximal sequence of decimal digits. It rejects a missing number and checks the literal's magnitude.

{{code: ADH-07/parse.hpp region=lexer}}

The arithmetic helper performs its operation in a widened intermediate and checks the result before converting. It uses the GNU C++ wider integer extension available under the project toolchain. If a problem guarantees all operations fit in signed 64-bit, ordinary arithmetic may suffice, but establishing that bound is part of the solution. The cursor rejects a magnitude exceeding the largest signed 64-bit positive value even when a minus sign comes before it. That follows the stated literal contract.

Now implement the three rules.

- Factor: if a unary plus or minus appears, consume it and recursively read another factor. Otherwise, if an opening parenthesis appears, parse an expression and require a closing parenthesis. Otherwise read a number.
- Term: read a factor. As long as a multiplication follows, consume it, parse another factor, and multiply into the running result.
- Expression: read a term. While plus or minus follows, consume it, read another term, and update the running result.

{{code: ADH-07/parse.hpp region=descent}}

Finally run reads the outer expression and checks that no non-whitespace characters remain. This final condition matters. Input consisting of the number two, a space and the number three is not a valid expression. Returning the value two and ignoring the remaining character would be incorrect. Similarly, one followed by a trailing plus is invalid because an operand is required.

### Why it works

A factor object in this grammar is a number, a signed factor or a parenthesised expression. A term consists of one factor followed by zero or more multiplication-and-factor pairs. An expression consists of one term followed by zero or more plus-or-minus-and-term pairs. This grammar defines how the input can be built.

The parser follows those definitions. A factor uses the next character to choose an alternative. Unary alternatives consume their sign before recursively calling factor. The parenthesised alternative consumes an opening bracket and requires its matching closing bracket. The literal alternative consumes at least one digit. Every successful nested call makes progress and leaves the cursor after a valid parsed object. If expected syntax is missing, the parser rejects it.

Assume a factor returns its correct value and leaves the cursor immediately after the factor. A term begins with such a factor. Each multiplication loop step consumes exactly one additional factor and combines its value. By induction over the number of multiplication operators, the term value is correct. The expression function applies the same reasoning to terms and their plus and minus operators.

Operator precedence follows from the grammatical levels. An expression cannot add a term before that term has finished consuming its multiplications. Thus in 2+3*4, the term starting at three consumes multiplication and yields twelve before the expression adds it to two. The answer is fourteen. Parentheses make an entire expression act as one factor, allowing a different grouping.

Associativity follows from iterative combination. In 8-3-2, the expression loop first updates eight to five, then subtracts two, giving three. A parser that recursively groups the remaining subtraction as a right operand would instead calculate 8-(3-2)=7. Both could consume every character, but only the required left-associative grouping is correct.

The top-level complete-consumption check ensures that success recognises one whole expression. Together, the grammar, cursor invariant and evaluation rules establish correct recognition and arithmetic for our input contract.

### What it costs

Each token is consumed once. Peek may be called several times around a token, but each check is bounded except when it skips whitespace, and whitespace characters are consumed once. Parsing and evaluation are O(L) time for input length L.

The loops handle long runs of binary operators without recursively nesting each operator. Parentheses and unary signs do require recursion. Maximum stack depth is proportional to their nesting depth, with a constant number of calls between grammatical levels. A very deeply nested expression can overflow a machine stack even though its parsing time is linear. For tasks permitting extreme nesting, consider an iterative operator stack.

The evaluator stores only a cursor and intermediate running results, rather than a tree. If you need repeated evaluation for different variable values or a structured output, construct an expression tree as in [[ADH-07.03]]. That requires O(L) node storage but makes the grouped structure available for later computations.

Searching for the lowest-precedence operator in each remaining substring and recursively splitting at it may look easy. On a flat expression with many operators, repeated scans and substring copies can take quadratic time. The cursor approach avoids copying the suffix at every call.

### Example problem E1: Precedence and unary signs

Evaluate -2*(3+5)-(-4). The outer expression begins with a term. Its first factor consumes unary minus and parses literal two, giving -2. A multiplication follows, so parse the parenthesised expression 3+5 as the next factor. It gives eight. The product is -16.

The outer expression then sees binary subtraction and requests another term. That term starts with parentheses containing -4, so its value is -4. Subtracting it from -16 gives -12.

This case tests multiple features. Include small cases isolating each one as well. Two unary minuses followed by four should produce four. Two times negative three should produce -6. A single missing closing parenthesis must fail. Two adjacent literals separated by whitespace must fail. A trailing binary operator must fail.

When designing an independent check, separate lexical errors and arithmetic errors. A parser that consumes only a valid prefix might produce a mathematically correct value for that prefix but still fail syntax recognition. A valid expression whose intermediate product exceeds the permitted range requires arithmetic handling according to its stated contract.

### Example problem E2: A different grammar

Suppose a task defines arithmetic where every operation is fully parenthesised, such as (2+(3*4)). Its grammar may use one expression rule: a number, or an opening parenthesis followed by an expression, an operator, another expression and a closing parenthesis.

This grammar does not need expression and term levels because every grouping is explicit. A single recursive function can consume an opening bracket, parse the left child, require the operator, parse the right child and require the closing bracket. It can evaluate the two child values when returning.

However, the accepted language changes. A standalone 2+3*4 may be legal under our precedence grammar and illegal under the fully parenthesised grammar. You cannot reuse a parser without clarifying which forms the statement permits. Even familiar arithmetic symbols can have custom precedence, associativity and exponent rules.

A book exercise may also attach semantic properties to expression trees, such as variables or modular polynomial operations. Keep parsing separate from those semantics. The parser establishes which operations contain which children; a later evaluator applies the task-specific mathematics.

### Example problem E3: Handling very long input

A task allows a flat expression with two hundred thousand decimal literals separated by plus signs. A parser implementing addition as one recursive call per remaining operator could reach huge call depth. Our expression loop instead retains a running result and consumes terms one by one. Each term and factor returns before the next addition. Call depth stays small for the flat input.

Now change the input to two hundred thousand nested parentheses. The same recursive descent grammar consumes each character once, but nested calls accumulate. A linear algorithm does not guarantee safe stack use. In this case an explicit-stack parser can replace recursion if the statement permits that depth. Separate time complexity and stack complexity when evaluating a parsing solution.

### Where the picture breaks

Physical containers have visible boundaries. Text boundaries must be discovered by the grammar and cursor. Unary and binary minus use the same symbol but appear in different positions. The parser must know whether it expects an operand or an operator.

### Mistakes and misconceptions

> [!watch] Applying each operator as soon as it appears
> Reading 2+3*4 from left to right and computing at once gives 5, then 20. The value is 14, because the multiplication binds more tightly. Let the function for sums ask the function for products for a **complete** term before it adds.

> [!watch] Grouping subtraction from the right
> If the function for 8-3-2 reads 8 and then calls itself for the rest, it computes `8 - (3 - 2) = 7`. The value is 3. Use a loop: keep the result so far on the left, and subtract one term after the other.

> [!watch] Not checking that the input is used up
> For `2 3` the parser reads 2, sees no operator, and returns 2. The 3 is ignored, and wrong input looks valid. After the outermost call, the cursor must stand at the end of the text. If not, report an error.

> [!watch] Calling yourself without moving on
> For -5 the function sees the minus and calls itself for the factor behind it. If the cursor still stands on the minus, the same call repeats until the stack is full. Move the cursor **before** the recursive call. That rule holds for every recursive parser.

> [!watch] Not looking for the closing bracket
> In `(2+3*4` the inner expression ends at the end of the text. If the program only skips one character without a test, it reads outside or accepts the input. Check that the next character is `)`, then consume it, and report an error otherwise.

> [!watch] Checking for overflow after it has happened
> In 100000*100000 the product passes the limit of `int`, and testing the wrapped result tells you nothing. Compute in `long long` when the operands fit in 32 bits, and check the range afterwards. For larger values test before multiplying.

> [!watch] Passing copies of the rest of the text
> `parse(s.substr(1))` copies all remaining characters in each call. For an expression with 10^5 characters that adds up to 5·10^9. Keep one text and one position, and pass the position by reference.

### Check yourself

Which function handles multiplication?

<details class="answer">
<summary>Higher binding power</summary>

The function for terms. It multiplies factors in a loop, so a product is finished before the sum above it continues.

</details>

What happens at an opening parenthesis?

<details class="answer">
<summary>Nested expression</summary>

Consume it, parse a complete expression, and then require the closing bracket. The inner call stops there, because `)` is no operator.

</details>

Value of 9-4-2?

<details class="answer">
<summary>Left association</summary>

Three: `(9 - 4) - 2`. Grouped from the right it would be 7.

</details>

Why check the cursor after run?

<details class="answer">
<summary>Entire input</summary>

In `2+3)`, the part `2+3` is parsed without an error. Only the cursor shows that something is left over.

</details>

What determines recursive depth?

<details class="answer">
<summary>Nested structures</summary>

Brackets inside brackets, and chains of signs such as `---5`. A long flat sum runs in a loop and needs no extra depth.

</details>

Does this grammar permit division?

<details class="answer">
<summary>Declared operators</summary>

No. Extend the grammar, evaluator and tests if division is required.

</details>

### Change one thing

Remove the parentheses from 2*(3+4)-5, giving 2*3+4-5. Multiplication groups two and three, then the expression computes 6+4-5=5.

### Variants and extensions

For more operator levels, add grammar functions or use a precedence-climbing parser. Tokenisation may become a separate stage when the input contains names or multi-character operators.

### Verified program outputs

The finished program printed the following results. Try one row by hand before you read on.

{{trace: ADH-07/01.trace.md}}

### Quick recap

Recursive descent mirrors the grammar. Each function consumes its own input and leaves the cursor for its caller. The levels determine precedence, the accumulation rule determines associativity, and the top-level check verifies the full input.
