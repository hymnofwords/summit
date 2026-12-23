---
id: ADH-04.01
title: "Finding the key observation"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["finding the key observation", "key observation", "ad hoc problem", "constructive problem", "re-describe the operation", "what does the operation change", "relative positions", "equalise the numbers", "add to all but one", "cut into blocks", "at most one per block", "upper bound by blocks", "peaceful kings", "formula from an argument", "short formula problem", "do not simulate", "n up to 10^9 formula", "think before you code"]
---

> [!story] The relay team
> A coach lines up `n` runners on a track. Each runner stands at some distance behind the start line. She wants all of them on the same line before the relay begins, and she has a strange whistle. Each blast lets her pick one runner who must stay put, while every other runner steps one metre forward. An assistant watching from the stand wonders: "How many blasts does she need?" She could simulate. She could try every runner for every blast. Instead she asks a different question: "What does one blast change for the team?" The runners who step forward keep their distances from each other. Only the runner who stayed put falls one metre behind everyone else. A blast is the same as moving one runner one metre *back*, with the whole team shifted a metre forward. Now the answer is almost visible: every runner must be moved back until they all stand where the rearmost runner stands.

Many problems in the 1200–1400 range look like this. The statement describes a process or a rule. The input can be as large as `10^9`, so you cannot simulate it, and there is no famous algorithm to name. What you need is one sentence of insight, and after it the code is five lines long. This section is about finding that sentence. We will use two habits: *re-describe what an operation really changes*, and *cut the object into pieces so that each piece can contribute at most once*.

### The picture: the seesaw of gaps

> [!picture] Only the gaps between the runners matter
> The coach cares about the distances between runners, not about where the whole team stands on the track. Shifting the whole team by a metre changes nothing she cares about.
>
> | On the track | In the problem |
> |---|---|
> | the position of a runner | the number `a_i` |
> | one blast of the whistle | one operation: add 1 to all numbers except one |
> | the whole team stepping forward together | adding the same amount to every number: it keeps all the differences |
> | the runner who stayed put | the number that is *lowered* relative to the others |
> | all runners on one line | all numbers equal |
> | the rearmost runner | the minimum, which nobody ever needs to move *below* |
> | the total distance the coach must "take back" | the answer: the sum of `a_i - min` |

![Three rows of three boxes. The first row shows the numbers four, seven and five. The second row shows five, seven and six after adding one to everyone except the seven. The third row shows four, six and five, which has the same gaps as the second row, as if the seven had been lowered by one.](img/lens.svg)

The picture shows the move that matters most in this section. You take an operation that looks awkward ("add 1 to *all but one*") and replace it with an equivalent one that is easy to think about ("subtract 1 from *one*"). The two are not equal as numbers; they are equal as far as the question is concerned, because the question only looks at differences. A good key observation often starts with the phrase "the problem only cares about...".

The trace plays the process for the numbers `4 7 5`. It prints the numbers after each blast and the total gap above the smallest number. The last column goes down by exactly one every time.

{{trace: ADH-04/raise.trace.md}}

### The idea in plain words

**Ask what an operation changes.** Do not ask what it does. "Add 1 to every number but one" does a lot: it touches `n - 1` numbers. But what *changes* for the question "are all numbers equal?" The answer is small: one number lost a step on all the others. Whenever an operation touches many items in the same way, look for the part that is the same for all of them and cancel it.

**Find a quantity that moves in a fixed way.** Here the total gap `G = sum of (a_i - min)` is the key quantity. We will see that each blast lowers it by at most one, and that it can always be lowered by exactly one until it reaches zero. A quantity that moves one step at a time turns a hard process into a count.

**Cut into pieces that each contribute at most once.** The second habit works on a different kind of problem. If you must place as many objects as possible under a "do not touch" rule, split the board into small regions in which only one object can ever stand. The number of regions is then an upper bound. If you can also place one object in every region, the bound is the answer.

**Every observation needs two halves.** One half says that the answer cannot be better than some number. The other half builds a solution that reaches that number. In the first problem below, the "cannot be better" half comes from the equal-level argument; in the second problem it comes from the blocks.

**An observation is not yet a solution.** After you have a guess, you still need the argument. A formula that matches three small cases may fail on the fourth. Section 03 shows how to find formulas from small cases. Here we practise the other direction: start from an argument and let the formula follow from it.

### A tiny example by hand

**Raise all but one.** Numbers `4 7 5`. The smallest number is 4. The gaps above it are `0, 3, 1`, a total of 4. So the answer should be 4. The trace gives a real sequence of four blasts: leave out number 2, number 2 again, number 3, and number 2 once more.

Let us check the claim with a table of how often each number is chosen. If number `i` is chosen `c_i` times in `t` blasts, then number `i` has grown by `t - c_i`. For `4 7 5` and the trace above, `c = (0, 3, 1)` and `t = 4`, so the final numbers are `4 + 4 - 0 = 8`, `7 + 4 - 3 = 8` and `5 + 4 - 1 = 8`. All equal.

**Peaceful kings.** A king attacks the eight squares around it. Place as many kings as possible on a `3 x 5` board so that none attacks another. Cut the board into `2 x 2` blocks starting from the top-left corner. The rows 1-2 and 3 make two rows of blocks (the second is only one square tall). The columns 1-2, 3-4 and 5 make three columns of blocks (the last is only one square wide). That is `2 x 3 = 6` blocks. Any two squares in the same block are neighbours, so a block holds at most one king. So at most 6 kings fit. Now place a king in the top-left square of each block: rows 1 and 3, columns 1, 3 and 5. Two such squares are at least two apart in a row or a column, so they never touch. Six kings fit. The answer is 6.

### The precise version

**Raise all but one.** If number `i` is chosen `c_i` times in `t` blasts, `sum c_i = t`, and number `i` ends at `a_i + t - c_i`. All numbers end equal exactly when `a_i - c_i` has the same value `L` for every `i`. Because `c_i >= 0`, we need `L <= min a_i`. Then `t = sum c_i = sum (a_i - L)`. The smaller `L` is, the larger `t` is, so the best choice is `L = min a_i`.

{{code: ADH-04/snippets.cpp region=lower-others}}

**Peaceful kings.** Rows and columns each give `ceil(size / 2)` pieces. The number of blocks is the product, and it is both an upper bound (one king per block at most) and reachable (a king in the top-left square of every block).

{{code: ADH-04/snippets.cpp region=king-blocks}}

Rules to remember:

1. **Write the operation as a change.** What differs before and after? Cancel what is the same for everyone.
2. **Look for a quantity that moves by a known step** with every operation. Its starting value is then the number of operations.
3. **Prove the lower bound and build the matching solution.** Either half alone is a guess.
4. **Cut into pieces when objects must keep apart.** The number of pieces bounds the number of objects.
5. **Let the size of the input steer you.** If `n` goes up to `10^9`, the answer is a formula; if it goes up to `2 * 10^5`, a single pass is expected.

### Why it works

**In one breath.** After an operation only the differences between the numbers matter, so each blast can reduce the total gap by one at most, and a good choice reduces it by exactly one. For the kings, each block holds one king at most, and one king per block is possible.

**The full argument for the first problem.** Let `c_i` be the number of times number `i` is chosen and `t = sum c_i` the number of blasts. The order of blasts does not matter: after all of them, number `i` is `a_i + t - c_i`. For all numbers to be equal we need `a_i - c_i = L` for some `L`, so `c_i = a_i - L`. The counts cannot be negative, so `L <= a_i` for all `i`, that is `L <= min`. The total `t = sum (a_i - L) = S - nL` where `S` is the sum. This is smallest when `L` is as large as allowed, `L = min`. So no sequence uses fewer than `S - n * min` blasts. To reach it, choose number `i` exactly `a_i - min` times, in any order. After `t` blasts number `i` equals `a_i + t - (a_i - min) = min + t`, the same for every `i`.

**The full argument for the second problem.** Upper bound: the blocks cover every square exactly once, and a block holds at most one king because any two squares of a block are neighbours (they differ by at most one in each coordinate). So the number of kings is at most the number of blocks. Lower bound: put a king on every square whose row and column numbers (counting from 1) are both odd. Two such squares differ by at least 2 in the row number or at least 2 in the column number, so they are never neighbours. There is one such square in each block. So the blocks bound is reached.

**Check on the tiny example.** For `4 7 5`, `S = 16`, `n = 3`, `min = 4`, so `16 - 12 = 4`: matches the trace. For the `3 x 5` board, `ceil(3/2) * ceil(5/2) = 2 * 3 = 6`: matches the picture in the trace below.

{{trace: ADH-04/kings.trace.md}}

### What it costs

Both solutions are tiny. The first reads `n` numbers and does one pass for the minimum and one for the sum: `O(n)` time, `O(n)` memory (or `O(1)` if you track the minimum and the sum while reading). The second reads two numbers and does a constant amount of work. The expensive thing is not the program but the *wrong approach*: a simulation of the whistle is exponential, and a search over king positions is hopeless on a `10^9 x 10^9` board.

The size of the numbers deserves a second look. In the first problem each difference can be up to `2 * 10^9` and there can be `2 * 10^5` of them, so the answer reaches `4 * 10^14`. That needs `long long`. In the second problem the answer reaches `(5 * 10^8)^2 = 2.5 * 10^17`, which still fits into `long long`, but an `int` would overflow at once.

The run below is a reality check on the kings formula. It tries every placement of kings on every board up to `4 x 5` and compares the best with the block formula.

{{code: ADH-04/kings.run.md}}

### Example problem E1: raise all but one

> **Problem.** You are given `n` integers. In one operation you choose one of them and add 1 to every *other* number. Print the smallest number of operations after which all `n` numbers are equal.
>
> Limits: `1 <= n <= 2 * 10^5`, `-10^9 <= a_i <= 10^9`.
>
> Sample input: `3` and the numbers `4 7 5`. Sample output: `4`.

The sample is the one of the trace: four blasts and all numbers equal 8.

**Plan.**
1. **Observation.** Adding 1 to all numbers except one is the same, for the differences, as taking 1 away from that one number.
2. **Formula.** The answer is `sum of (a_i - min)`.
3. **Check.** If all numbers are equal already the sum is 0.

{{code: ADH-04/raise.teach.cpp region=solve}}

The sum is kept in a `long long`. Negative numbers cause no trouble: only the differences `a_i - min` are added, and all of them are at least 0.

The program was compared with a slow one that runs a breadth-first search over the real operation, trying every choice of the number to leave out at every step, on 1 to 4 numbers from 1 to 5. The hand-made inputs include one number, two equal numbers, `3 5`, `1 2 3`, three equal numbers, `1 1 1 5`, `5 1 1 1`, `1 2 3 4`, `4 1 4` and `1 5`.

**Cost.** `O(n)` time.

**Contest version.** The same two passes, with `scanf`.

{{code: ADH-04/raise.contest.cpp region=snippet}}

### Example problem E2: peaceful kings

> **Problem.** A chessboard has `r` rows and `c` columns. A king attacks the eight squares next to it, diagonals included. Print the largest number of kings you can place so that no king attacks another.
>
> Limits: `1 <= r, c <= 10^9`.
>
> Sample input: `3 5`. Sample output: `6`.

**Plan.**
1. **Upper bound.** Cut the board into `2 x 2` blocks. At most one king per block.
2. **Construction.** One king in the top-left square of every block.
3. **Formula.** `ceil(r / 2) * ceil(c / 2)`, written with integer division as `((r + 1) / 2) * ((c + 1) / 2)`.

{{code: ADH-04/kings.teach.cpp region=solve}}

The program was compared with a slow one that tries every set of squares on boards up to `4 x 4` and keeps the largest set with no two touching. The hand-made inputs include `1 1`, `1 2`, `2 2`, `1 5`, `5 1`, `3 3`, `3 4`, `4 3`, `4 4`, `3 5`, `2 5`, `5 3` and `1 9`.

**Cost.** `O(1)` time.

**Contest version.**

{{code: ADH-04/kings.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the runners stop helping
> The track is a good way to see "only the gaps matter". It misses some things that matter in code and in other problems.
>
> | The coach says | What to remember |
> |---|---|
> | shifting the whole team changes nothing | true only when the *question* ignores the shift; if the goal were "everyone reaches 100", the level would matter |
> | the gaps are all that counts | the gaps are not enough when numbers have limits (for example, they must stay below some bound during the process) |
> | any order of whistles works | true here because every blast has the same effect; in processes where the order changes the result, the counting argument needs more care |
> | the rearmost runner never moves back | in the model the "taking back" is only a way of counting; in the real process nobody moves back and the whole team climbs together |

### Mistakes and misconceptions

> [!watch] Trusting a formula that matched the samples
> A rule that fits the sample may be false for other inputs. After you get an idea, find the reason that it must hold, and check the reason on a very small case by hand.

> [!watch] Changing the question
> "Add 1 to all but one" and "take 1 from one" agree for *differences*. They disagree if the question asks for the final value of a number. Replace the operation only when the question allows it.

> [!watch] Rounding the number of blocks down
> A `3 x 5` board has three columns of blocks, the last only one square wide. Writing `(r / 2) * (c / 2)` gives `1 * 2 = 2`. Always round up: `(r + 1) / 2`.

> [!watch] Using `int` for the answer
> With `r = c = 10^9` the answer has 18 digits. The product of two `int` values overflows before it is stored in a `long long`. Make at least one factor `long long` first.

> [!watch] Counting the blocks but never building the matching solution
> An upper bound is only half of the work. If the bound cannot be reached, the real answer is smaller. For the kings, the top-left squares prove that it is reached; always write the construction down.

> [!watch] Simulating "to be safe"
> A simulation of the whistle or a search over king positions is not safe, it is slow. When the limits say `10^9`, look for the formula.

> [!watch] Watching the numbers instead of their differences
> For `4 7 5` you write down all numbers after each move, and they grow without end. Nothing seems to come to rest. The question is only whether they are **equal**, so subtract the smallest one: `0 3 1`. In this view each move lowers one gap by 1, and the answer 4 can be read off.

### Check yourself

**1. Hand run.** The numbers are `2 2 5`. What is the answer to the raise-all-but-one problem, and how many times is each number chosen?

<details class="answer">
<summary>Show answer</summary>

The minimum is 2, so the gaps are `0, 0, 3` and the answer is 3. The third number is chosen three times and the other two are never chosen. After three blasts the first two are 5 and the third stays at 5.

</details>

**2. A different whistle.** Each blast now subtracts 1 from every number except the chosen one. What is the answer?

<details class="answer">
<summary>Show answer</summary>

Now the chosen number is *raised* relative to the others, so every number must be brought up to the maximum. The answer is the sum of `max - a_i`. The proof is the mirror image: number `i` ends at `a_i - t + c_i`, all equal means `a_i + c_i = L` with `L >= max`, and `t = sum (L - a_i)` is smallest for `L = max`.

</details>

**3. Kings on a line.** What is the answer for `r = 1` and `c = 7`?

<details class="answer">
<summary>Show answer</summary>

The formula gives `1 * 4 = 4`: kings on squares 1, 3, 5 and 7. Two kings on a single row must have a gap of at least one square between them, so seven squares allow four.

</details>

**4. Why one per block?** Why can a `2 x 2` block never hold two kings?

<details class="answer">
<summary>Show answer</summary>

Any two squares in a `2 x 2` block differ by at most one in the row and at most one in the column. So they are neighbours, horizontally, vertically or diagonally, and the kings would attack each other.

</details>

**5. Overflow.** With `r = c = 10^9`, which part of `((r + 1) / 2) * ((c + 1) / 2)` overflows if `r` and `c` are `int`, and how do you fix it?

<details class="answer">
<summary>Show answer</summary>

Each factor is about `5 * 10^8`, which fits an `int`, but their product is `2.5 * 10^17`, which does not. Read `r` and `c` as `long long` (or cast one factor to `long long` before multiplying).

</details>

**6. Spot the bug.** A student writes the answer for the kings problem as `(r / 2) * (c / 2)` and says that it passes `4 4`. Is the code right?

<details class="answer">
<summary>Show answer</summary>

No. It rounds down. For `3 5` it gives `1 * 2 = 2`, but six kings fit. It only agrees when both `r` and `c` are even. The blocks at the edge, which may be one square wide, count as blocks too.

</details>

### Variants and extensions

- **Wider berth.** If kings must be further apart, so that two kings need a gap of `d` empty squares, use blocks of `(d + 1) x (d + 1)`. The answer becomes `ceil(r / (d + 1)) * ceil(c / (d + 1))`. The Practice pack has a version with blocks of different height and width.
- **Other pieces.** Other chess pieces need other arguments: a rook problem splits by lines, a bishop problem splits by colour and by diagonal.
- **Different whistles.** An operation that adds `K` to all but one number turns into "subtract `K` from one"; then the numbers can only be brought down in steps of `K`, and a new condition appears (all numbers must leave the same remainder). That condition is an *invariant*, the subject of [[ADH-04.02]].
- **Counting instead of minimising.** If the question asks *how many* ways rather than the least number, the same re-description often turns a messy count into a simple one; see [[CMB-01]].

### What to practise next

- Go on to [[ADH-04.02]] for quantities that never change.
- For the raise-all-but-one problem, write down what happens if the operation adds 2 to every number but one. Which numbers can then be made equal?
- For the kings, work out the best number of kings on a `5 x 5` board by hand and draw them.

### Quick recap

- Ask what an operation changes for the question, not what it does to the data.
- "Add to all but one" is "subtract from one" as far as differences go.
- A quantity that changes by a fixed step per operation turns a process into a count.
- To bound objects that must keep apart, cut the board into pieces that hold one object each.
- Always pair the bound with a construction that reaches it.
- Large limits (`10^9`) are a hint that the answer is a formula.
