## The 60-second version

**The harder AtCoder contests (ARC and AGC) reward one clear thought, followed by short code.** The statements are short, the limits are honest, and no knowledge of rare data structures is demanded. This makes them the best training for "how do I find an idea?".

- **What is different**, how limits speak, and the strongest single tool, counting contributions: [[CON-12.01]].
- **Constructive problems:** first the condition, then the builder: [[CON-12.02]].
- **Reading terse solutions**, claim by claim, even Japanese ones: [[CON-12.03]].

The working loop: calculate small cases by hand, write a brute force, print a table, guess, test, prove, and only then write the solution.

## Use this when

- **The statement is short and bare**, and nothing suggests a known structure.
- **You must output an object** or say that none exists.
- **An operation may be used any number of times**, and the question is what can be reached.
- **You do not understand an editorial** after the third reading.

**Not this article:**

- A general plan for being stuck: [[IDX-stuck]].
- Constructive problems at an earlier level: [[ADH-08]] and [[ADH-10]].
- Fast transforms, needed for some late counting problems: [[ALG-04]].

## When you're stuck on a problem like this

1. **Read the limits again.** Which complexity do they allow? Which one do they refuse?
2. **Solve `n = 1, 2, 3` completely by hand.**
3. **Let a brute force print a table**, and look at differences, remainders and impossible cases.
4. **Simplify:** only 0 and 1, all different, `k = 1` or `k = 2`, a path in place of a tree.
5. **Search for what never changes:** parity, sum, remainder, order of some elements, number of pieces.
6. **Exchange the order of counting:** what contributes, and how often?
7. **Go backwards:** which last step leads to the goal?
8. **Look at the extremes:** the largest element, the first place, the smallest solution.
9. **Say aloud what you know.** The missing sentence is often the solution.

## Cheat card

| Form of the problem | First thought |
|---|---|
| sum over all pairs, pieces, subsets | contribution of each element, digit or edge |
| "can `A` be changed into `B`?" | invariant plus reachability |
| least number of operations | what does one operation repair at most? |
| print any solution | necessary condition, steps of one, greedy with a look at the rest |
| count modulo 998244353 | a unique description of each object, then DP or a formula |
| game with two players | small table, look for symmetry ([[GAM-01]]) |
| very large `n`, small `k` | formula, matrix or periodicity |
| permutation | cycles, inversions, places and values exchanged |

**A plan for a virtual contest**

| Time | What to do |
|---|---|
| first 5 minutes | read the first three problems and their limits |
| until the first is solved | paper; the first one is often shorter than you think |
| in the middle | the problem with the best relation of points and progress, not in order by force |
| if stuck for 25 minutes | write down what you know, read another problem, come back |
| last 15 minutes | no new problem; test and finish |
| afterwards | the first unsolved problem, with the method of [[CON-12.03]] |

**Mistakes that cost the most time**

1. Writing code before the thought is clear.
2. Believing a pattern after three values.
3. Taking a necessary condition as enough.
4. Not using the samples.
5. Reading the editorial after ten minutes.

**Which question belongs to which observation?** Keep these pairs in mind when you look at your table of small cases:

- *The answers grow by the same factor.* Is there an independent choice in each step?
- *The impossible cases form a line or a remainder class.* Which quantity stays the same under every operation?
- *The answer hardly ever changes when `n` grows.* Is there an upper limit, such as 2 or 3 moves that are always enough?
- *Only the largest and smallest elements seem to matter.* Can everything in between be ignored?
- *The answer is the same for an input and its reverse.* Is there a symmetry which can halve the work?
- *One single input breaks the pattern.* Is it an exception with a small `n`, or is the guess wrong?

**An example of the whole process.** "A row of `n` lamps is given, some on, some off. In one move, one may switch two neighbours at the same time. What is the largest number of lamps that can be on?" Step 2: for `n = 2` with one lamp on: it stays at one. Step 5: each move changes the number of lamps that are on by −2, 0 or 2: the parity is fixed. Reachability: any two lamps can be switched by a chain of moves. So the answer is `n`, if the number of lamps that are off is even, otherwise `n − 1`. You have seen this before: it is the sign problem in other clothes. Recognising such relatives is what the study of these contests trains.

### From idea to habit

After each solved or read problem, write one line into a list with three columns: the form of the statement, the thought, the place where you got stuck. After thirty problems, read the list from top to bottom. You will notice two things:

- **The thoughts repeat.** "Contribution of an edge", "parity", "go backwards", "the largest element first" cover a large part of all entries. For each of them, choose your clearest example. This is your own cheat card, and it will be better than the one above.
- **Your sticking points repeat too.** Some people always begin to code too early. Others prove for an hour what a table would have shown in two minutes. Whoever knows their own pattern can put a rule against it: "no keyboard for the first ten minutes", or "a table after fifteen minutes at the latest".

**A row of this list, as a pattern.** Statement: "sum over all connected pieces of the largest element". Thought: "for each element, in how many pieces is it the largest?". Stuck at: "looked for a segment tree for 40 minutes, because of the word *largest*". Next time I notice it by: "a **sum** over all pieces is asked, not the value for one piece". The last sentence is the most valuable one. It connects the words of a statement with the thought, and just this connection is missing when one has "never had the idea".

Read the list aloud once a month, only the last column. It takes three minutes.

Do the same with problems that you solved without help. There the question is: what put you on the right track? People often do not know this themselves. If you can name it, you can do it again on purpose, and it no longer depends on a good day.

### Which problems first?

| Your level | A good choice |
|---|---|
| 1600–1900 | the last problems of ABC, and the first one or two of ARC |
| 1900–2200 | the middle of ARC |
| 2200–2500 | the later problems of ARC, the first of AGC |
| 2500 and above | the second and third of AGC, with time and patience |

These are rough values. More important than the number is the feeling: a problem fits if you have an idea after half an hour, but not the solution. If you solve four out of five, go up. If you solve none in two weeks, go down one step, without feeling bad about it.

**Two kinds of training that belong together.** In the first kind, you work against the clock: a full virtual contest. It trains choosing, testing and staying calm. In the second kind, you have no clock: one hard problem, for a whole evening if necessary. It trains thinking for a long time without giving up. Those who only do the first become fast at what they already can do. Those who only do the second fail in contests because of the time.

**How often?** One contest per week as a virtual one, with the full time, and afterwards one unsolved problem worked through completely. This brings more than five contests without the second part.

### Practice assignment

The folder holds three original tasks, one for each section, with a starter file each and a local checker.

```text
node check.mjs 01
```

#### 1. The short statement

Given n integers, print the sum of XOR over all pairs.

```input
3
1 2 3

```

```output
6
```

#### 2. The raffle tickets

Given n, k and s, print YES and k different numbers from 1 to n with sum s, choosing the largest possible numbers first, or print NO.

```input
6 3 11

```

```output
YES 6 4 1
```

#### 3. The translated page

Negating two adjacent elements any number of times, print the largest possible total.

```input
3
-1 5 5

```

```output
9
```

### Where to return if you get stuck

- Task 01: contribution counting in [[CON-12.01]].
- Task 02: bounds and builder in [[CON-12.02]].
- Task 03: invariant and reachability in [[CON-12.03]].
