---
id: CMB-01.01
title: Adding and multiplying choices
level: L3
hard: false
prereqs: [LNG-10]
cues: ["how many ways", "count the number of possible codes", "count passwords of length between", "or means add, and means multiply", "at least one digit", "count the complement", "the answer may not fit in int", "how many strings of length k over an alphabet", "number of subsets is 2^n"]
---
> [!story] The bike lock
> A bike lock has four wheels, each showing a digit from 0 to 9. You have forgotten the code. How many codes might you have to try?
>
> You could start listing: 0000, 0001, 0002, … That works, but it is slow, and it gives no feeling for the answer until you finish. Here is a faster way to think. The first wheel can show 10 digits. Whatever it shows, the second wheel can show 10 digits, so the first two wheels together give 10 · 10 = 100 pairs. Each pair goes with 10 settings of the third wheel, and so on. The answer is 10 · 10 · 10 · 10 = 10,000 codes, found without writing a single one down.
>
> Programming problems ask "how many?" all the time: how many codes, paths, teams, orders, arrangements. The input sizes are chosen so that listing the answers one by one is far too slow. The program printed below lists door codes one by one: lengths 4 and 5 took 0.2 seconds, and length 6 alone took 6.3 seconds, because there are over two billion of them. A formula gives the same numbers instantly. This section gives you the two rules behind almost every such formula: **add** when the choices are separate cases, **multiply** when they happen one after another.

### The picture: a café set menu

> [!picture] Ordering from a set menu
> A café sells a lunch deal: **a soup or a sandwich, and a drink**. There are 3 soups, 4 sandwiches and 2 drinks.
>
> The menu card is printed in two parts. The top part has two lanes side by side: a soup lane and a sandwich lane. You pick **one lane**, then one dish from it. That gives 3 + 4 = 7 possible first choices, because a soup and a sandwich are different things and no dish is in both lanes.
>
> The bottom part lists the drinks. Whatever you chose on top, you then pick **one drink**. Every one of the 7 first choices can go with every one of the 2 drinks, so there are 7 · 2 = 14 lunches.
>
> | On the café menu | In counting |
> |---|---|
> | Picking one lane, soup **or** sandwich | The sum rule: add the sizes of separate cases |
> | No dish appears in both lanes | The cases must not overlap (they are **disjoint**) |
> | One dish from the top, **and** then one drink | The product rule: multiply the number of options at each step |
> | A lunch = a first choice plus a drink | One finished object = one sequence of choices |
> | A dish printed in both lanes | An overlap: it would be counted twice, so it must be subtracted once |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

There are two basic moves.
- **"Or" between separate cases: add.** If every object you count falls into exactly one of several groups, count each group and add the counts.
- **"And then" between steps: multiply.** If every object is built by a sequence of steps, and each step has the same number of options however the earlier steps went, multiply the numbers of options.

Most counting problems are a mix: split into cases, count each case as a sequence of steps, add the cases. When "what you want" is awkward to count, count **everything** and subtract **what you do not want**.

### A tiny example by hand

Here is the café, written out in full. The program printed every lunch:

{{trace: CMB-01/rules-menu.trace.md}}

The 14 rows match (3 + 4) · 2. Notice that the list is built exactly like the rule: the outer loop runs over the 7 first choices, the inner loop over the 2 drinks.

A second tiny example shows why multiplying works even when the options change. How many 2-letter codes can be made from the letters a, b, c, d if the two letters must be **different**? The first letter has 4 options. The second letter has only 3, but **which** 3 depends on the first letter. The count of options is always 3, and that is all the product rule needs.

![A tree of choices: 4 branches for the first letter, each with 3 branches for the second; 12 leaves ab to dc](img/choice-tree.svg)

{{trace: CMB-01/rules-tree.trace.md}}

### The precise version

Write |S| for the number of elements of a finite set S.

**The sum rule.** If the sets A₁, A₂, …, A_m are **pairwise disjoint** (no element is in two of them), then

$$|A_1 \cup A_2 \cup \dots \cup A_m| = |A_1| + |A_2| + \dots + |A_m|.$$

**The product rule.** The set A × B is the set of all pairs (a, b) with a from A and b from B. In general A₁ × A₂ × … × A_k is the set of all sequences whose i-th entry comes from A_i. Then

$$|A_1 \times A_2 \times \dots \times A_k| = |A_1| \cdot |A_2| \cdots |A_k|.$$

**The general product rule.** Suppose each object is a sequence of k choices, and:
- there are c₁ options for the first choice;
- for each first choice, there are exactly c₂ options for the second (the options may depend on the first choice, their number may not);
- and so on, up to c_k options for the last choice, whatever the earlier choices were.

Every allowed object must be produced by exactly one choice sequence. If each step has the stated count, there are c₁ · c₂ · … · c_k objects. For zero steps there is one sequence, the empty one, and its count is the empty product 1.

**Three counts that follow at once.**
- **Strings.** A string of length k over an alphabet of n symbols is k choices of n options each: n^k strings. A 4-wheel lock: 10^4, including codes starting with zero. Binary strings of length k: 2^k. The empty string is the one string of length zero.
- **Subsets.** A subset of an n-element set is decided by n yes-or-no questions: "is element 1 in it? is element 2 in it? …". Each answer has 2 options, so an n-element set has 2^n subsets, counting the empty set and the whole set. This is the reason a bitmask of n bits can stand for any subset (the bitmask article, BITS-01).
- **Complement.** If U is everything and W is what you want, then |W| = |U| − |U without W|. This is the sum rule read backwards: U splits into the wanted part and the unwanted part.

**Overlaps.** If two sets A and B may share elements, the sum |A| + |B| counts every shared element twice. Subtract them once:

$$|A \cup B| = |A| + |B| - |A \cap B|.$$

For three or more sets the fix has more terms. That is inclusion–exclusion, the main tool of the next combinatorics article (CMB-02).

> [!booknote] The same rules in the books
> Lehman, Leighton and Meyer build all of counting on a few named rules: the product rule, the sum rule, the generalized product rule and, later, the division and bijection rules [[book:MCS:665|(p. 657 printed)]], [[book:MCS:667|(p. 659 printed)]]. Their plan is worth copying: get very good at counting **sequences**, then turn every other counting question into a question about sequences. Sannemo calls the first two the addition and multiplication principles [[book:PAPS:265|(p. 253 printed)]], and Cormen and co-authors call them the rules of sum and product [[book:CLRS:1515|(Appendix C.1)]].

The overlap formula, worked out on a small case by the program: 3-symbol codes over a, b, 1, 2 that start **or** end with a digit.

{{trace: CMB-01/rules-overlap.trace.md}}

Codes that start with a digit: 2 · 4 · 4 = 32. Codes that end with a digit: also 32. Codes that do both were counted in each, 2 · 4 · 2 = 16 of them, so the answer is 32 + 32 − 16 = 48, which the program confirmed by checking all 64 codes one by one.

### Why it works

**The sum rule.** Count the union by walking through it. Every element is in exactly one A_i, so it is counted once, in the term |A_i|, and nowhere else. Nothing is missed, because every element of the union is in some A_i. Nothing is counted twice, because the sets do not share elements.

**The product rule, by induction on the number of steps k.**
- **Base case, k = 1.** There are c₁ objects: one for each option.
- **Hypothesis.** Sequences of the first k − 1 choices number c₁ · … · c_{k−1}.
- **Step.** Group the full sequences by their first k − 1 choices. Each group holds exactly c_k sequences, one for each option of the last choice, because the number of last options is c_k whatever came before. The groups do not overlap, since they have different beginnings. By the sum rule, the total is (number of groups) · c_k = c₁ · … · c_{k−1} · c_k.

**Check on a small example.** The 2-letter codes with different letters: 4 groups (by first letter), each with 3 codes. 4 · 3 = 12, and the trace listed 12.

**Where the proof needs its condition.** The step uses "each group holds exactly c_k". If the number of options at some step varies with earlier choices, the groups may have different sizes. Multiplying by a single group size is then invalid. Then you split into cases with the sum rule, or use a different method.

### What it costs

The formulas need only a few multiplications. A product of k factors is k − 1 multiplications, and n^k by repeated multiplication is k of them. (The fast way, binary exponentiation, needs only about log₂ k; it appears in [[CMB-01.04]].)

Listing is a different story. The door-code count below for lengths 4 to 6 is 1,295,749,520 codes, and the program that builds every code and checks it took 6.3 seconds for length 6 alone, which has 36^6 = 2,176,782,336 codes. Length 7 has 36 times as many codes as length 6, so listing it would take about 36 times as long. The formula answers every length up to 12 in microseconds.

The real limit for formulas is **size**: the answers grow very fast.
- `int` holds up to about 2.1·10^9. A 7-character code over 36 symbols already has 36^7 ≈ 7.8·10^10 possibilities.
- `long long` holds up to about 9.2·10^18. 36^12 ≈ 4.7·10^18 still fits; 36^13 does not.
- Beyond that, problems ask for the answer **modulo** a number such as 10^9 + 7. Section [[CMB-01.04]] shows how.

### Example problem E1: Door codes

> **Problem.** An office keypad has A letter keys and D digit keys. A door code is a sequence of keys of length between lo and hi. The building rules say a code must **start with a letter** and must contain **at least one digit**. For each of t keypads, print how many codes are allowed.
>
> Limits: 1 ≤ A, 0 ≤ D, A + D ≤ 36, 1 ≤ lo ≤ hi ≤ 12, t ≤ 10^5.

**Plan.**
1. Codes of different lengths are different codes, so split by length and **add** (sum rule).
2. For one length L, "at least one digit" is awkward to count directly: the digit could be anywhere, and there could be several. Count the complement instead: all codes that start with a letter, minus those among them with **no** digit.
3. Codes of length L that start with a letter: A options for the first key, then A + D options for each of the other L − 1 keys. Product rule: A · (A + D)^(L−1).
4. Codes with no digit at all are made only of letters: A^L of them. They all start with a letter, so they all sit inside the set of step 3.
5. The answer is the sum over L from lo to hi of A · (A + D)^(L−1) − A^L.

**Does it fit?** The biggest value the code ever holds is A · 36^11 with A + D = 36 and L = 12, at most 36^12 ≈ 4.7·10^18. A short program tried every A from 1 to 36 with D = 36 − A, lo = 1 and hi = 12: the largest answer, about 3.56·10^18, comes at A = 29. Both are below the `long long` limit of about 9.2·10^18, as long as every power is computed exactly.

{{code: CMB-01/doorcodes.teach.cpp region=count}}

The program printed the count for A = 26, D = 10 and lengths 4 to 6, length by length:

{{trace: CMB-01/rules-codes.trace.md}}

The code was checked against a program that builds every code and tests the two rules directly, on 1,000 random small keypads and 5 hand-made inputs, including D = 0 (no code can contain a digit, so the answer is 0) and lo = 1 (a single key cannot be both a letter and a digit).

Each keypad costs O(hi²) multiplications here, fewer than 300, which is nothing for t = 10^5.

**Contest version.** It keeps two running powers instead of recomputing them, so each keypad costs O(hi). Note the `break`: without it, the loop would compute one power too many after the last length, and for A + D = 36 that power, 36^13, overflows. A copy of the loop without the `break` is kept as a bug demo. On 36 letters, 0 digits and length 12, its checking build stopped with "Illegal instruction", while the normal build printed the right answer, 0, by luck: the overflow happened after the last use of the value, so nothing showed it.

{{code: CMB-01/doorcodes.contest.cpp region=snippet}}

### Where the picture breaks

The café menu is a good picture for "or" and "and then", but real counting problems differ from it in three ways.
- **The options at a step may depend on earlier steps.** On the menu, the drinks are the same whatever you ate. In the 2-letter code with different letters, the second options change. The product rule still works if the **number** of options is fixed. If even the number changes (for example "the second letter must come later in the alphabet than the first"), it does not.
- **The cases may overlap.** A menu lane never shares a dish with another lane. In counting problems, "codes that start with a digit" and "codes that end with a digit" do share codes, and adding them counts the shared ones twice.
- **Order may or may not matter.** A lunch "soup then tea" is a sequence. But if you were choosing 2 drinks to take away, "tea and juice" and "juice and tea" would be the same purchase, and the product rule alone would count it twice. Dividing out such repeats is the subject of [[CMB-01.02]].

### Mistakes and misconceptions

> [!watch] Adding where you should multiply
> "A soup **and** a drink" is 3 · 2 = 6, not 3 + 2 = 5. Smallest breaking case: 1 soup and 1 drink: adding gives 2 lunches, but there is only 1. Say the problem out loud: "and then" means multiply.

> [!watch] Multiplying where you should add
> "A soup **or** a sandwich" is 3 + 4 = 7, not 3 · 4 = 12. Smallest breaking case: 1 soup or 1 sandwich: multiplying gives 1 choice, but there are 2. Separate cases add.

> [!watch] Adding cases that overlap
> Codes that start or end with a digit are not 32 + 32 = 64 but 48, because 16 codes do both. Smallest breaking case: 1-symbol codes over {a, 1} that start with a digit or end with a digit: 1 + 1 = 2, but only the code "1" qualifies. Before adding, ask: "can one object be in two cases?"

> [!watch] The complement of "at least one" is "none"
> "At least one digit" = all − "no digit". It is not all − "exactly one digit", and not "one digit somewhere" times "anything elsewhere". That last product, D · L · (A + D)^(L−1), counts a code once for each of its digits: "11" over {a, 1} is counted twice. Smallest breaking case: A = 1, D = 1, L = 2: the product gives 1 · 2 · 2 = 4, but only "a1", "1a", "11" have a digit, which is 3.

> [!watch] Using the product rule when the number of options changes
> "Two-letter codes from a, b, c, d where the second letter comes later in the alphabet" is not 4 · 3. After d there is nothing; after a there are 3 options. The true count is 3 + 2 + 1 + 0 = 6. Split by the first letter and add.

> [!watch] `std::pow` for whole numbers
> `std::pow` works with `double`, which has only about 16 significant digits. The program printed `(long long)std::pow(35, 11)` next to the exact value:
>
> {{trace: CMB-01/rules-pow.trace.md}}
>
> The cast lands on the wrong number by 5. Multiply in a loop with `long long`, as `power` does above, or use binary exponentiation.

> [!watch] Overflow hides inside a correct formula
> 36^12 fits in a `long long`; 36^13 ≈ 1.7·10^20 does not, and signed overflow is undefined behaviour in C++. A particular unchecked run may appear to wrap, or the compiler may produce a different outcome. Work out the largest value your formula can reach before you write the code. If it exceeds the signed 64-bit range, check whether the problem requests a modulus, a wider integer type or an arbitrary-precision exact answer; see [[CMB-01.04]].

> [!watch] Off by one in a range of lengths
> "Lengths from 4 to 6" is three lengths: 4, 5 and 6. A loop `for (len = lo; len < hi; len++)` drops length 6. In general, the whole numbers from lo to hi number hi − lo + 1.

### Check yourself

**1. Predict the output.**
A restaurant has 4 starters, 5 mains and 3 desserts. A meal is a main with **either** a starter **or** a dessert (exactly one of the two). How many meals are there?

<details class="answer">
<summary>Answer</summary>

5 · (4 + 3) = 35. Choose the main (5 options), then choose one extra from the starters or the desserts, which are separate lanes: 4 + 3 = 7 options.

</details>

**2. True or false, with a reason.**
A set with 10 elements has 1,024 subsets, including the empty set.

<details class="answer">
<summary>Answer</summary>

True. Each of the 10 elements is in or out, 2 options each, and the answers are independent: 2^10 = 1,024. The answer "no element is in" gives the empty set, and "every element is in" gives the whole set.

</details>

**3. Find the bug.**
A student counts 3-digit PIN codes (digits 0–9, repeats allowed) that contain at least one 7 like this: "the 7 can be in 3 positions, and the other two digits are anything: 3 · 10 · 10 = 300". What is wrong, and what is the right answer?

<details class="answer">
<summary>Answer</summary>

Codes with two or three 7s are counted more than once: "777" is counted 3 times, "717" twice. Use the complement: all codes minus codes without a 7, 10^3 − 9^3 = 1000 − 729 = 271.

</details>

**4. What changes if …**
… in the door-code problem, the code must also **end** with a digit (and still start with a letter)? Is the "at least one digit" rule still needed?

<details class="answer">
<summary>Answer</summary>

A code that ends with a digit already contains a digit, so the "at least one digit" rule is automatic. For length L ≥ 2 the count is A · (A + D)^(L−2) · D: first key a letter, last key a digit, the L − 2 keys between them anything. Length 1 gives 0, because one key cannot be both a letter and a digit.

</details>

**5. Explain to a friend.**
Why does the general product rule still work for 2-letter codes with different letters, although the second letter's options depend on the first?

<details class="answer">
<summary>Answer</summary>

The rule only needs the **number** of options to stay the same. After any first letter, exactly 3 letters are left. So the codes split into 4 groups of exactly 3, which is 4 · 3 = 12. The options themselves differ from group to group, but each group has the same size.

</details>

**6. Predict the output.**
How many 8-bit strings start with 1 or end with 00?

<details class="answer">
<summary>Answer</summary>

Start with 1: 2^7 = 128. End with 00: 2^6 = 64. Both: the first bit is 1 and the last two are 00, so 2^5 = 32. The union is 128 + 64 − 32 = 160.

</details>

### Variants and next steps

- **Orders and arrangements.** When the steps pick distinct items in order (seats, running orders), the product becomes n · (n − 1) · (n − 2) · …: permutations, in [[CMB-01.02]].
- **Choices where order does not matter.** Teams and committees: [[CMB-01.03]], which divides out the orders.
- **Very large answers.** "Print the answer modulo 10^9 + 7": [[CMB-01.04]].
- **Three or more overlapping conditions.** Inclusion–exclusion (CMB-02).
- **Rules that tie neighbouring choices together.** "No two equal neighbours" still fits the product rule (k options, then k − 1 each time), but "no three equal in a row" does not. Then count with dynamic programming over positions (DP-01).
