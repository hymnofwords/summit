---
id: CMB-01.07
title: The pigeonhole principle
level: L3
hard: false
prereqs: [CMB-01.05]
cues: ["prove that there always exist two", "at least one box contains", "n + 1 numbers, two with the same remainder", "a subarray with sum divisible by n always exists", "two subsets with equal sum", "the sequence must repeat", "guaranteed to find", "worst case how many must you take", "the answer always exists, find one", "ceil(N / m)"]
---
> [!story] Socks in the dark
> It is early morning, the light is broken, and your drawer holds a mix of black, grey and white socks. How many socks must you pull out to be **sure** of two of the same colour?
>
> Two socks are not enough: they might be black and grey. Three are not enough either: black, grey and white. But the fourth sock must match one of the first three colours, because there are only three colours. So four socks always give a pair, however unlucky you are.
>
> This is the pigeonhole principle: if there are more objects than boxes, some box gets at least two. It sounds too simple to be useful, but it proves that things **must** exist: two numbers with the same remainder, a block of an array whose sum is divisible by n, a repeat in a sequence. In programming, it often tells you that an answer always exists, and where to look for it.

### The picture: pulling socks in the dark

> [!picture] Socks and colours
> Each sock you pull goes into the pile of its colour. You cannot choose which pile, because it is dark. The question is only how many piles there are, and how many socks you have pulled.
>
> | In the drawer | In the pigeonhole principle |
> |---|---|
> | The socks you pulled | The objects (the "pigeons") |
> | The colours | The boxes (the "holes") |
> | Each sock has exactly one colour | Each object goes into exactly one box |
> | "Sure to get a pair" | Some box has at least two objects, whatever happens |
> | Thinking of the unluckiest draw | The worst case: spread the objects as evenly as possible |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

If you put more than m objects into m boxes, at least one box holds two or more. More generally, if you put N objects into m boxes, with m ≥ 1, some box holds at least ⌈N/m⌉ objects. The ceiling notation means rounding up to a whole number.

To use it, you must name three things: the **objects**, the **boxes**, and the **rule** that puts each object into a box. The rule must give every object exactly one box. Then you count: if there are more objects than boxes, two objects share a box, and "sharing a box" is usually exactly what you want to prove.

### A tiny example by hand

Take any six whole numbers. Two of them have the same remainder when divided by 5, because there are only five possible remainders: 0, 1, 2, 3 and 4. The program took six numbers and sorted them into boxes by remainder:

{{trace: CMB-01/pigeon-remainders.trace.md}}

Box 2 holds 17 and 42, and box 3 holds 8 and 33. Their differences, 25 and 25, are divisible by 5: two numbers with the same remainder always have a difference divisible by 5.

### The precise version

**The pigeonhole principle.** If N objects are put into m boxes and N > m, then some box holds at least 2 objects.

**The general form.** If N objects are put into m boxes, then some box holds at least ⌈N/m⌉ objects. Equivalently, if N > k · m, some box holds at least k + 1.

**As a statement about functions.** If f: A → B and |A| > |B|, then f is not one-to-one: there are two different a, a' in A with f(a) = f(a'). This is the other side of the bijection rule of [[CMB-01.05]].

**Five standard uses.**
1. **Remainders.** Among any n + 1 whole numbers, two have the same remainder modulo n, so their difference is divisible by n.
2. **Prefix sums.** Among any n whole numbers a₁, …, a_n, some non-empty block a_(i+1) + … + a_j has a sum divisible by n. This is Example problem E1 below.
3. **Repeats in a sequence.** If x₀, x₁, x₂, … are made by a rule x_(t+1) = f(x_t), and every value is one of m possible values, then some value repeats within x₀, …, x_m. From that point on, the sequence goes round a cycle. For example, the remainders in the long division of 5 by 13:

{{trace: CMB-01/pigeon-decimal.trace.md}}

   Only 12 nonzero remainders exist. A zero remainder would terminate the division; otherwise a repeat occurs among the first 13 nonzero remainder states. Here it came after 6, and that is why 5/13 = 0.384615 384615 … repeats forever.

4. **Same-sum subsets.** Any 9 different numbers from 1 to 60 contain two different subsets with the same sum. There are 2⁹ = 512 subsets, but the sum of a subset is at most 52 + 53 + … + 60 = 504, so there are only 505 possible sums. The program tried it with 9 numbers:

{{trace: CMB-01/pigeon-samesum.trace.md}}

   If two subsets with the same sum share numbers, removing the shared numbers from both keeps the sums equal. Since all the original numbers are strictly positive, after removing common elements both remaining subsets must be non-empty. They are disjoint and have the same sum.

5. **Divisibility by odd parts.** Among any n + 1 distinct integers from 1 to 2n, one divides another, for n ≥ 1. Write each number as 2^e times an odd number, its "odd part". There are only n odd numbers from 1 to 2n, so two of the chosen numbers have the same odd part, and the smaller one divides the larger. The program sorted six numbers from 1 to 10 into the five boxes:

{{trace: CMB-01/pigeon-divides.trace.md}}

> [!booknote] Pigeonholes in the books
> Lehman, Leighton and Meyer state the principle as a fact about functions, and stress that the hard part is choosing what the pigeons and the holes are [[book:MCS:684|(p. 676 printed)]], [[book:MCS:685|(p. 677 printed)]]. Their same-sum example uses 90 numbers of 25 digits each. The principle proves that two subsets with equal sums exist, but says nothing about how to find them; the authors offered a prize for a pair, and students won it only with clever search programs [[book:MCS:686|(p. 678 printed)]], [[book:MCS:688|(p. 680 printed)]]. They also describe a card trick in which the magician names a hidden card, built on a pigeonhole argument [[book:MCS:689|(p. 681 printed)]]. With five cards the trick works. With four it cannot: there are 270,725 hands of four cards, but the assistant can show only 52 · 51 · 50 = 132,600 ordered rows of three cards, so some row would have to stand for two different hands [[book:MCS:693|(p. 685 printed)]]. Zeitz has a whole section of contest problems, including the "block divisible by n" fact [[book:ZTZ:96|(p. 80 printed)]], [[book:ZTZ:99|(p. 83 printed)]]. Engel calls it the box principle and solves the same kind of problem about games played on consecutive days [[book:ENG:73|(p. 59 printed)]], [[book:ENG:74|(p. 60 printed)]].

### Why it works

**The principle.** Suppose every box held at most one object. Then there would be at most m objects in total. But there are N > m. So some box holds two or more.

**The general form.** Suppose every box held at most k objects. Then there would be at most k · m objects. If N > k · m, that is impossible, so some box holds at least k + 1. With k = ⌈N/m⌉ − 1, we get k · m < N, which gives the ⌈N/m⌉ form.

**Check on a small example.** 7 objects in 3 boxes: ⌈7/3⌉ = 3. Indeed, 2 + 2 + 2 = 6 < 7, so the boxes cannot all have at most 2. And 3 + 2 + 2 shows that 3 is the best you can guarantee.

**The prefix-sum fact.** Let P₀ = 0 and P_j = a₁ + … + a_j for j = 1 to n. These are n + 1 numbers (the objects). Put each into the box of its remainder modulo n (n boxes). Two of them, P_i and P_j with i < j, share a box, so P_j − P_i = a_(i+1) + … + a_j is divisible by n. The block is not empty, because i < j.

**Two people at a party with the same number of friends.** At a party of n ≥ 2 people, the number of people each one shook hands with is between 0 and n − 1: n possible values for n people, so the principle does not apply yet. But 0 and n − 1 cannot both occur: someone who shook hands with everybody shook hands with the person who supposedly shook nobody's hand. So only n − 1 values are possible, and two people share one.

### What it costs

The principle itself is a proof, and it costs nothing to run. But the proof can be **constructive** or not:
- In the prefix-sum fact, the boxes are remainders, there are only n of them, and an array of size n finds the shared box in O(n).
- In the same-sum fact, the boxes are sums. For 9 small numbers, a table of 505 sums finds a repeat at once. For 90 numbers of 25 digits, as in the booknote, the proof still says that a repeat exists, but there are 2⁹⁰ subsets and too many possible sums for any table. The principle guarantees the pair but does not give a fast method to locate one. Finding it within practical resource limits can be difficult.

So when a problem says "prove that an answer always exists, and find one", look for a pigeonhole argument whose boxes are few enough to keep in an array.

### Example problem E1: A multiple-of-n stretch

> **Problem.** You are given n integers a[1], …, a[n]. Find a stretch a[l..r] (1 ≤ l ≤ r ≤ n) whose sum is divisible by n. Such a stretch always exists. Print the shortest one as "l r"; if there are several of that length, print the one with the smallest l.
>
> Limits: 1 ≤ n ≤ 2 · 10^5, |a[i]| ≤ 10^9.

**Plan.**
1. The prefix sums P₀ = 0, P₁, …, P_n are n + 1 numbers, and there are n remainders. By the pigeonhole principle, two of them share a remainder: a stretch always exists.
2. A stretch a[i+1..j] works exactly when P_i and P_j have the same remainder modulo n.
3. For each j, the shortest good stretch that ends at j starts right after the **latest** earlier i with the same remainder. Keep an array `last[x]`: the latest index whose prefix has remainder x.
4. Go through j = 1 to n, and keep the best stretch found so far. Replace it only when the new one is strictly shorter, so that among equally short ones the first, with the smallest l, stays.

**By hand.** For a = 4 9 2 6 8 (n = 5):

{{trace: CMB-01/pigeon-prefix.trace.md}}

![Six prefix sums modulo 5: prefixes zero and three have the same remainder, giving the shortest interval one through three.](img/prefix-pigeonholes.svg)

Remainder 0 appears at j = 0 and j = 3, so the stretch a[1..3] = 4 + 9 + 2 = 15 works. Remainder 4 appears at j = 1 and j = 5, so a[2..5] = 25 also works, but it is longer. The program prints 1 3.

{{code: CMB-01/stretch.teach.cpp region=stretch}}

**Contest version.**

{{code: CMB-01/stretch.contest.cpp region=snippet}}

**Cost.** O(n) time and O(n) memory: one pass, one array of n remainders.

**How it was tested.** Against a program that tries all stretches by length and then by start, on 1,000 random arrays of up to 60 numbers (small positive numbers, numbers up to ±10^9, and numbers that are 1 more than a multiple of n, where only the whole array works), and on 8 hand-made inputs, including n = 1, a negative number, and 2000 ones, where only the whole array works.

### Where the picture breaks

- **Every object must go into exactly one box.** A sock that is half black and half white breaks the count. In proofs, check that the rule gives every object one box, with no object left out.
- **"At least two in a box" says nothing about which box.** The drawer does not tell you which colour you will get twice. Proofs by pigeonhole often do not tell you where the pair is; E1 works only because the boxes are few enough to search.
- **Equal is not always what you want.** Two numbers with the same remainder have a difference divisible by n, which is useful. Two socks of the same colour are a pair. But two subsets with the same sum may share elements: you have to do a little more (remove the shared ones) to get the object you really want.
- **The worst case matters, not the likely case.** "4 socks" is the number that works even for the unluckiest draw. With many socks of each colour, you would usually get a pair sooner, but "usually" is not "always".

### Mistakes and misconceptions

> [!watch] Too few objects
> n numbers and n remainders do not force a repeat. Smallest breaking case: the numbers 0 and 1 modulo 2 have different remainders. The principle needs **more** objects than boxes. In E1, that is why P₀ = 0 is counted: without it there are only n prefix sums.

> [!watch] Forgetting the empty prefix in E1
> Without P₀ = 0, a stretch that starts at position 1 is never found. Smallest breaking case: n = 1, a = [5]. The answer is the whole array, 1 1, but with only P₁ there is no pair to find.

> [!watch] Negative remainders
> In C++, `(-1) % 2` is −1, so `last[prefix % n]` can use a negative index and read outside the array. Use `((prefix + a[j]) % n + n) % n`, as the code does. Smallest breaking case: n = 2, a = [−1, 2], where P₁ = −1.

> [!watch] The general form rounded the wrong way
> N objects in m boxes give a box with at least ⌈N/m⌉ objects, not ⌊N/m⌋ + 1. Smallest breaking case: 4 objects in 2 boxes. ⌈4/2⌉ = 2 is right, but ⌊4/2⌋ + 1 = 3 is wrong: 2 and 2 is possible.

> [!watch] Answering the wrong "how many to be sure" question
> "Sure of two socks of the same colour" and "sure of two white socks" are different questions. With 6 black, 5 grey and 4 white socks in the drawer, the first needs 4 socks. The second needs 6 + 5 + 2 = 13, because in the worst case all the black and grey socks come first.

> [!watch] Keeping the first index instead of the last
> If `last[x]` keeps the **first** index with remainder x, E1 still finds a valid stretch, but not always the shortest one. Smallest breaking case: n = 3, a = [1, 2, 3]. The remainders of the prefix sums are 0, 1, 0, 0. With the first index, j = 3 pairs with P₀, and the program prints 1 2. With the latest index, j = 3 pairs with P₂, giving the stretch 3 3, which is shorter.

> [!watch] Expecting the proof to give an algorithm
> The same-sum proof for 90 large numbers shows that two subsets with equal sums exist, but gives no way to find them: listing 2⁹⁰ subsets is impossible. A pigeonhole proof is an algorithm only if the boxes can be listed and searched.

### Check yourself

**1. Predict the output.**
A drawer has red, blue, green and yellow socks, many of each. How many must you pull out to be sure of a pair? To be sure of three socks of one colour?

<details class="answer">
<summary>Answer</summary>

A pair: 4 colours, so 5 socks. Three of one colour: in the worst case 2 of each colour come first, 8 socks, so 9 socks. That is the general form: N > 2 · 4 needs N = 9.

</details>

**2. True or false, with a reason.**
Among any 13 people, two were born in the same month.

<details class="answer">
<summary>Answer</summary>

True: 13 people (objects), 12 months (boxes), 13 > 12.

</details>

**3. Predict the output.**
What does the E1 program print for n = 4 and a = 1 2 3 4?

<details class="answer">
<summary>Answer</summary>

The prefix sums are 0, 1, 3, 6, 10, with remainders 0, 1, 3, 2, 2 modulo 4. The first repeat is remainder 2 at j = 3 and j = 4, giving the stretch a[4..4] = 4, which is divisible by 4. It has length 1, so it is the shortest: the program prints 4 4.

</details>

**4. Find the bug.**
```text
vector<int> last(n, -1);
long long p = 0;
for (int j = 1; j <= n; j++) {
    p = (p + a[j]) % n;
    if (last[p] != -1) { print(last[p] + 1, j); return; }
    last[p] = j;
}
```

<details class="answer">
<summary>Answer</summary>

The code has three problems for E1. last[0] is never set to 0, so a stretch starting at position 1 is missed (n = 1, a = [5] prints nothing). And p can be negative for negative numbers, which gives a negative index. Set last[0] = 0 before the loop, and use ((p + a[j]) % n + n) % n. (It also stops at the first stretch found, not the shortest, which is fine if the problem asks for any stretch.)

</details>

**5. What changes if …**
… a team plays at least one game every day for 30 days, and at most 45 games in total? Show that on some run of consecutive days it played exactly 14 games.

<details class="answer">
<summary>Answer</summary>

Let s₁ < s₂ < … < s₃₀ be the running totals after each day. They are between 1 and 45. Add 14 to each: s₁ + 14, …, s₃₀ + 14 are between 15 and 59. That is 60 numbers, all from 1 to 59. Two must be equal, and since the s's are all different (and so are the s + 14's), it must be some s_j = s_i + 14. Then on days i + 1 to j the team played exactly 14 games.

</details>

**6. Explain to a friend.**
Why must the digits of 1/n (written as a decimal) eventually repeat?

<details class="answer">
<summary>Answer</summary>

Each step of long division has a remainder from 0 to n − 1, and the next digit and remainder depend only on the current remainder. After at most n + 1 steps, two steps have the same remainder (pigeonhole), and from then on the division does exactly the same thing again. A remainder of 0 means the decimal ends, which is a repeat of zeros.

</details>

### Variants and next steps

- **Harder pigeonhole problems** with clever boxes (points in a square, monotone subsequences of length √n by Erdős–Szekeres, repeated pigeonhole): MTH-04.
- **Counting the stretches** with sum divisible by n, instead of finding one, uses the same `last` array as a count of each remainder: for every box with c prefixes, C(c, 2) stretches. The tools of [[CMB-01.03]] finish it.
- **Cycle detection** in x → f(x): the repeat guaranteed by the pigeonhole principle can be found with O(1) memory by Floyd's "tortoise and hare" method (NT-05).
- **Permutation cycles.** Applying a permutation again and again must come back to the start: NT-05.
- **The start of this article.** Counting rules: [[CMB-01.01]].
