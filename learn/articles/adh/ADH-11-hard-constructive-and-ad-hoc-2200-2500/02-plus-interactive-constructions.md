---
id: ADH-11.02
title: "Interactive constructions"
level: L7
hard: true
prereqs: [ADH-09.04, ADH-11.01]
cues: ["interactive construction", "hidden tournament", "Hamiltonian path", "find a spanning tree by queries", "binary search without sorted order", "query limit", "set queries"]
---

> [!story] The ladder of champions
> Every pair of 1,000 players has met once, and one of each pair won. You may not see the results. You may ask "did a beat b?" and you get yes or no. Line all players up so that each one beat the next, using at most 10,000 questions.
>
> There are 499,500 pairs, so reading every result is out. And nobody said the results make sense: a may beat b, b beat c, and c beat a.

An **interactive** problem is a conversation. Your program asks, the judge answers, and at the end you give a result. [[ADH-05]] and [[ADH-09]] taught the rules of the conversation, how to search by questions, and how to count the questions you must ask. Here you **build an object** from the answers, so the two skills meet.

The habit that works: keep a partial object that is already correct, and grow it one step at a time. Every question must pay for part of that growth.

### First picture: slotting into a queue

> [!picture] A newcomer joins a line-up
> A queue of players stands so that each beat the person behind. A newcomer must squeeze in without breaking that rule. This extends the insertion idea of induction on a line.
>
> | In the queue | In the program |
> |---|---|
> | the queue as it stands | a correct answer for k players |
> | the newcomer | player k+1 |
> | asking someone "did you beat me?" | one query |
> | the gap where they slot in | the insertion position |
> | the queue stays correct | the invariant |

**Where the picture breaks.** A real queue is often sorted by height, so everyone before you is taller. Here there is no such order. Only the two neighbours of your gap matter.

### A second picture: closing in on a bridge

> [!picture] Searching along a fence
> You know the sheep left the field somewhere. You know one end of the fence has sheep outside and the other does not. Check the middle and keep the half where the change happens.
>
> | At the fence | In the program |
> |---|---|
> | left end: someone beat the newcomer | the lower boundary |
> | right end: newcomer beats them | the upper boundary |
> | walk to the middle post | ask about the middle player |
> | a gap between two posts | where to insert |

**Where the picture breaks.** A fence may have many breaks. We need only one, and the two ends guarantee at least one.

### The idea in plain words

Add players one at a time. Binary search for a gap: the player before it beat the newcomer, and the newcomer beat the player after it. You do not need the line to be sorted. You only need the two ends of your search range to keep their promises.

### Trace

Five players: 1 beats 2 and 4; 2 beats 3 and 5; 3 beats 1 and 4; 4 beats 2 and 5; 5 beats 1 and 3. It contains cycles.

{{trace: ADH-11/04.trace.md}}

Look at newcomer 4. Player 2 did not beat 4, so 4 goes somewhere before 2. Player 1 did beat 4, so 4 goes after 1. The gap is between them.

![Player 5 asks two questions and slots between players 2 and 3.](img/insert.svg)

{{code: ADH-11/path.hpp region=solve}}

`beats` is a function, not a table. That lets you test the logic against a hidden table, and then swap in real input and output.

### Why it works

**The claim.** After k players, the line has each player beating the next.

**Base.** One player is a correct line.

**Step.** Search positions 0 to k for the newcomer x. Keep these two promises: lo is 0 or line[lo-1] beat x, and hi is k or x beat line[hi]. Both hold at the start. Ask about mid. If line[mid] beat x, set lo to mid+1, and the first promise holds. Otherwise x beat line[mid], because every pair has a winner, so set hi to mid and the second holds. The range shrinks each time. When lo equals hi, the player before beat x, and x beat the player after. Insert there. ∎

Note what was **not** used: that line[0] beat line[5], or any order between far players. This also proves a theorem: every complete set of results has such a line. The proof is the algorithm.

> [!pause] Why can you not use `std::sort` with `beats` as the comparison?
>
> <details class="answer">
> <summary>What does sort require?</summary>
>
> It requires that "before" is transitive. With a cycle it is not, so the behaviour of the call is undefined. Insert by hand instead.
>
> </details>

### Counting the questions

Searching k+1 gaps takes at most ceil(log2(k+1)) questions. Added over k from 1 to 999 this is at most 8,977. The function `lineUpLimit` computes it. When each player beats every later one, the program asked 7,987. A linear scan from the front asked 499,500.

Can anyone do better? Suppose the judge's results are transitive, so that one player order explains them all. Then the only valid line is that order, and there are n! possible orders. Each yes-or-no question at best halves them. So you need at least log2(1000!) questions in the worst case, about 8,530. The bound 8,977 is close to it. This is the information bound of [[ADH-09.04]] used on a construction.

### A second route: merge two lines

Split the players into two halves and build a line for each. Now merge them. Look at the two heads and ask which one beat the other. Output the winner and repeat.

Why does the output stay correct? Suppose the last player written came from the first line. It beat the next player of that line, because the line is correct. It also beat the head of the other line, because that is why it was written. So whichever head comes next, the link is good. The leftover tail is already a correct line.

This is merge sort with the same honest promise. Top-down merge sort on 1,000 items uses at most 8,977 comparisons, the same number as before. A test on 200 random tables of 1,000 players gave valid lines every time, with at most 8,296 questions. Use whichever you can write without a slip. Write the merge yourself: the library sorts assume transitivity.

> [!pause] In the merge, a head from the second line was just written. Why may the first line's head follow it?
>
> <details class="answer">
> <summary>Who beat whom when it was written?</summary>
>
> The second head was written because it beat the first head. That first head is still waiting, so the link holds.
>
> </details>

### The adaptive judge

The judge need not fix the table in advance. It can choose each answer late, as long as the answers never contradict a real table. In a tournament every new pair is free, so any answer is consistent. Your proof must hold against every possible sequence of answers, and ours does: it never assumed anything about pairs it did not ask.

### Writing the real program

{{code: ADH-11/snips.cpp region=ask}}

Three details matter. Flush after every question, which `std::endl` does. Stop at once if the judge replies -1. Keep queries inside one function, so your test version can replace it.

### Example problem E1: the hidden cables

> A network of n houses is connected by some hidden cables. You may ask: "is there any cable between group A and group B?", with A and B disjoint. Find n-1 cables that connect all houses.

**First attempt.** Ask every pair: 499,500 questions at n = 1,000.

**The idea.** Grow a connected set, starting from house 1. The whole network is connected, so **some** cable leaves your set. Find one: you need its inside end and its outside end.

**Halving, twice.** Split the set in two and ask whether the first half touches the outside. If yes, keep it, otherwise keep the second half, which needs no question. You reach one house a. Now halve the outside the same way against {a}. You reach b, and a-b is a real cable.

![The known houses on the left and the rest on the right; halving finds one crossing cable.](img/halve.svg)

{{trace: ADH-11/05.trace.md}}

{{code: ADH-11/tree.hpp region=solve}}

**Why it works.** The invariant: the chosen list always touches the other list. It holds at first because the network is connected. If the first half touches, keep it. Otherwise every crossing cable starts in the second half. A list of one that touches the other side is an end of a real cable.

**The second search must use {a}, not the whole set.** Finding b against all of `in` gives a house that touches **someone** inside, not necessarily a. On the cables 1-2, 1-4, 2-3, with {1,2} inside, separate searches return the pair 1-3, which is not a cable. The correct search gives 1-4.

**Cost.** Each new house costs at most ceil(log2 t) + ceil(log2 (n-t)) questions, where t is the current size. For n = 1,000 the total is at most 17,934. The judge's work per question is its own, and yours is O(n) per step.

### Testing without a judge

A test harness plays the judge: it holds the secret table, answers, counts questions and checks the result. The repository test runs 1,200 random tournaments and 1,200 random networks, then checks the output really is a line or a tree within the limit. That is how you debug an interactive program: the error appears on your machine with the secret visible.

### Designing a construction by queries

Use this order when you meet a new one.

1. **Picture the finished object** and ask what one more piece would look like.
2. **Define the partial object** that is correct at every step.
3. **Ask what you must learn** to attach the next piece.
4. **Turn that into a yes/no search** over candidates, so each question halves them.
5. **Add up the questions** and compare with the limit.
6. **Check the adversary:** does each step stay true whatever the answers are?

### Where the pictures break

A queue suggests a stable order. Tournaments have none, and the line can change shape as players arrive. The fence picture assumes the two ends disagree. If a question's answer does not decide which half keeps the property, halving fails.

### Mistakes and misconceptions

> [!watch] Testing only the front
> Put the newcomer first if it beats the first player, else last. With 1 beats 2 and 3, and 3 beats 2, this gives 1 2 3, but 2 did not beat 3.

> [!watch] Starting hi at size - 1
> The newcomer can never go at the end. With 1 beats 2, the program prints 2 1.

> [!watch] Asking about the two ends separately
> The question "is it below 1?" and then "is it above 3?" says that a place lies between them, but not that 1 and 3 are neighbours. The pair 1-3 is then reported although no cable joins them. Halve the range until the two ends are neighbours in the line you have built.

> [!watch] Running on a disconnected network
> With two houses and no cables, the code still returns the pair 1-2, a cable that does not exist. It relies on the statement's promise of connectivity.

> [!watch] Asking the whole list each time
> A linear scan is correct and needs 499,500 questions on the ordered case. The limit counts, not only the answer.

> [!watch] Forgetting to flush
> Your question is still in the buffer. The judge waits for it, you wait for the answer, and the time runs out. It looks like a slow program. Use `endl` or `cout.flush()` after **each** question.

> [!watch] Going on after −1
> After a forbidden question the judge answers −1 and stops. If you treat −1 as an ordinary answer, the program goes on asking and waits for ever. The verdict then says "time limit", and you search in the wrong place. Test each answer, and leave the program at once.

### Check yourself

**1. Predict.** The line holds 7 players. At most how many questions for the next one?

<details class="answer">
<summary>Eight gaps</summary>

Three, since 2^3 = 8.

</details>

**2. True or false.** The line produced is the only valid one.

<details class="answer">
<summary>Try a three-cycle</summary>

False. With 1>2>3>1, the lines 1 2 3, 2 3 1 and 3 1 2 all work.

</details>

**3. What if** lo is set to mid instead of mid+1?

<details class="answer">
<summary>Two items left</summary>

With a range of size 1, mid equals lo and a yes changes nothing. The loop never ends.

</details>

**4. Find the flaw.** "The judge is adaptive, so my invariant may break."

<details class="answer">
<summary>What did you assume?</summary>

The invariant records only answers already given. Later answers cannot take them back.

</details>

**5. Compute.** How many questions at most for 4 players?

<details class="answer">
<summary>Add ceilings</summary>

`1 + 2 + 2 = 5`. The players are inserted one after another by binary search: into a line of 1, 2 and 3 players this needs 1, 2 and 2 questions.

</details>

**6. Explain it back.** Why does E1 never need a question "is anything crossing"?

<details class="answer">
<summary>The promise</summary>

The network is connected and some house is outside, so a crossing cable exists.

</details>

**7. What changes if** a question may only name one house and one group?

<details class="answer">
<summary>Which halving survives?</summary>

The second search still works. For the first, ask each inside house against the outside, or keep a list of houses known to have outside neighbours.

</details>

**Change one thing.** Players may draw. Predict first. A draw breaks "otherwise x beats line[mid]". The line with "did not lose to" still works, but a strict winner chain may not exist.

### Quick recap

- Grow a correct partial object.
- Binary search needs only two honest ends.
- Count questions and compare with the information bound.
- Test with a judge you write yourself.
