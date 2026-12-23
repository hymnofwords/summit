---
id: ADH-13.08
title: "Programs that run twice: hiding a message in what you may choose"
level: L8
hard: false
prereqs: [ADH-13.06, CMB-03.01]
cues: ["your program is run twice", "first run encodes, second run decodes", "communication problem", "the order of the set is lost", "combinatorial number system", "card trick"]
---

> [!story] The magician and the assistant
> Somebody in the audience draws five cards from a deck. The assistant looks at them, puts one into a pocket, and lays the other four on the table in a row. Now the magician enters the room, looks at the four cards and names the hidden one.
>
> No signs, no marks on the cards. Everything the magician knows is in the four cards and their order. This is not only a trick. It is a type of contest problem: **your program is run twice.** The first run sees everything and may send only a little. The second run sees only what was sent.

### The picture

> [!picture] A letter through a narrow slot
> Between the two runs there is a wall with a slot. Only a special kind of object fits through: a set of numbers, a permutation, a few bits. Any freedom you have in **choosing** the object can carry information.
>
> | At the wall | In the task |
> |---|---|
> | the letter you would like to send | the secret `x`, or the missing part |
> | the objects that fit through the slot | all allowed outputs of the first run |
> | the person behind the wall | the second run, with no memory of the first |
> | somebody shuffles the objects on the way | "the order is lost" |
> | an agreed code book | the same function in both runs |

![First run, narrow slot, second run](img/twice.svg)

### The idea in plain words

Start by counting. How many different secrets are there, and how many different objects can the first run send? If there are fewer objects than secrets, no code exists, and you have misunderstood the task. If there are enough, you need a rule that gives each secret its own object, and that both runs can compute.

The best tool for this is numbering: list all allowed objects in a fixed order, and send object number `x`. The two directions are "the `x`-th object" and "the rank of the object" ([[CMB-03.01]], [[CMB-03.02]]).

### A tiny example by hand

You may send a **set** of 3 different numbers from 0 to 4. On the way the set is shuffled. How large a secret can you send?

There are `C(5, 3) = 10` sets, so `x` from 0 to 9. List the sets by their largest number, then by the second largest:

| x | set | x | set |
|:---:|:---:|:---:|:---:|
| 0 | 0 1 2 | 5 | 0 2 4 |
| 1 | 0 1 3 | 6 | 1 2 4 |
| 2 | 0 2 3 | 7 | 0 3 4 |
| 3 | 1 2 3 | 8 | 1 3 4 |
| 4 | 0 1 4 | 9 | 2 3 4 |

For `x = 7`: sets without the 4 are the numbers 0 to 3, that is `C(4, 3) = 4` sets. As `7 ≥ 4`, the set contains 4, and the rest is `7 - 4 = 3`. Among the pairs from 0 to 3, `C(3, 2) = 3` avoid the 3. As `3 ≥ 3`, the set contains 3, and the rest is 0. The smallest single number is 0. So the set is `{0, 3, 4}` ✓.

Back again: `C(4, 3) + C(3, 2) + C(0, 1) = 4 + 3 + 0 = 7` ✓.

> [!pause] What is the simplest code if the numbers may go up to 39 and you want to send 20 bits with 20 numbers?
>
> <details class="answer">
> <summary>Answer</summary>
>
> For the bit `i`, send `2i` or `2i + 1`. The order does not matter, since `number / 2` tells the bit's place. That wastes a lot: `C(40, 20)` is about `1.4 · 10^11`, so 37 bits would fit. If the limits allow the simple code, take it.
>
> </details>

### The precise version

Every number `x` below `C(n, k)` can be written in exactly one way as `C(c_k, k) + … + C(c_1, 1)` with `n > c_k > … > c_1 ≥ 0`. This is the **combinatorial number system**.

To encode, go through `v = n - 1` down to 0. If `x ≥ C(v, k)`, take `v`, subtract, and lower `k`. To decode, sort the numbers downwards and add the binomials.

{{code: ADH-13/twice.main.cpp region=subsets}}

### Why it works

There are `C(v, k)` sets of `k` numbers below `v`. They come first in the list. If `x` is smaller than this count, the set avoids `v`. Otherwise it contains `v`, and what remains is the position among the sets of `k - 1` numbers below `v`. Decoding undoes the same subtractions. The shuffling does no harm, since a set can always be sorted again.

**In one breath.** Whoever can count the objects can number them.

### Example problem E1: the five cards

> **Problem.** First run: you get five different cards of a deck with 52. Print four of them in an order of your choice. Second run: you get these four in the printed order. Print the fifth.

**Counting first.** The second run sees one of `52 · 51 · 50 · 49` ordered rows, about 6.5 million. There are `C(52, 5)`, about 2.6 million, hands. So it is possible, but not by much. Three cards in an order can carry only `3! = 6` messages, while 48 cards could be the hidden one. So the **choice** of the hidden card must help too.

**Idea 1: the suit is free.** Five cards, four suits. By the pigeonhole principle, two cards have the same suit ([[CMB-01.07]]). Hide one of them, and put the other one first in the row. So the magician knows the suit.

**Idea 2: the distance is at most 6.** Place the 13 ranks on a circle. Between two different ranks, one of the two ways round has at most 6 steps. Choose the hidden card so that it is 1 to 6 steps **ahead** of the shown one.

**Idea 3: six orders.** The other three cards can be laid in 6 orders. Sort them in an agreed way, and use the order number 1 to 6 for the number of steps.

{{code: ADH-13/twice.main.cpp region=cards}}

**An example.** The hand: 3♥, 9♥, K♠, 5♦, 2♣. From 3 to 9 it is 6 steps forward, from 9 to 3 it is 7. So show 3♥ first, hide 9♥, and lay the other three in the sixth order, the largest one first. The magician sees 3♥, counts 6 steps, and says 9♥ ✓.

This trick is printed in *Mathematics for Computer Science* with the matching argument behind it ([[book:MCS:722|MCS, PDF p. 722]]): hands on one side, rows of four on the other. Each hand has `5 · 4! = 120` rows, and each row belongs to 48 hands. As 120 is larger than 48, Hall's condition holds, and a code exists even before anybody has found it ([[GR-10.06]]).

> [!pause] How large may a deck be for this trick at most?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Each row must not belong to more hands than each hand has rows: `N - 4 ≤ 120`, so `N ≤ 124`. A code for 124 cards exists, but it is less pretty.
>
> </details>

### More slots and their tricks

**One element is lost or changed.** Send a check value along: the sum modulo something, or the XOR of positions. For a list of bits in which one may be flipped, the XOR of the indices of all ones (together with one parity bit) shows where it happened. That is the idea of the Hamming code. For a task such as "a permutation, one element is removed", the missing element can be found from the sum, so its **place** carries extra information.

**A graph with hidden labels.** The first run sees a graph with numbered vertices, the second one sees it with new numbers. Then only properties that do not depend on the numbers get through: degrees, distances, the shape. Send the message in the degrees, for example with a path as a ruler and further edges as bits.

**Colours on a tree or a graph.** The first run colours the vertices with few colours. The second run stands on a vertex, sees only the colours nearby and must find the way to the root. A classic answer is "depth modulo 3": three colours tell which neighbour is the parent. With only two colours, a longer pattern along the path is needed.

**Both runs must agree without knowing each other.** Two players each get a part, and both must print the same value. Look for something that both can compute: a minimum, a sorted order, an invariant.

### A second worked example: two bits per element

> The first run gets an array `a` of length `n` and may write a string of `2n` bits. The second run gets only the string and must answer range minimum queries with the **position** of the minimum.

Counting: there are `n!` arrays, but only the comparisons matter. Two arrays with the same Cartesian tree ([[DS-12.06]]) give the same answers. The number of such trees is the Catalan number, less than `4^n`, so `2n` bits are enough. And the stack writes the code by itself: for each element, a 0 for each pop and a 1 for the push. The second run replays the stack from the bits.

The way of thinking is worth more than the example. **Do not send the data. Send only what the questions can distinguish.**

### A plan for the contest

1. Count secrets and messages. Note how much room there is.
2. Lots of room: take the simplest code, with fixed fields for each part.
3. Little room: number the objects, or use a matching argument, or search by program for small cases.
4. Write one function `encode` and one `decode`, and put both into a local test: random secret, encode, disturb as the statement allows, decode, compare.
5. Only then write the reading of "first" and "second".

The fourth step is the most important one. The online judge will tell you only "wrong answer", often without saying which run was at fault.

### Where the picture breaks

> [!picture] Where the slot misleads
>
> | The picture suggests | What is true |
> |---|---|
> | you can keep a file or a variable | the two runs share nothing but the output; random seeds from the clock differ as well |
> | the messenger is friendly | the order may be chosen by an opponent who knows your code |
> | enough messages mean an easy code | counting proves only that a code may exist; it must also fit the rules of each single case |

### Mistakes and misconceptions

> [!watch] Random numbers in one run only
> The first run shuffles with a start value from the clock, the second one with another. Then the second run decodes a message that nobody wrote. If both need the same random order, use the **same fixed** start value in both.

> [!watch] Trusting the order of a set
> You send {4, 0, 2} and hide something in this order. The judge hands over 0, 2, 4. "In any order" means that the order carries no message. Sort in the second run, and put the message only into **which** numbers you choose.

> [!watch] Two different ways of counting
> The first run counts the secrets from 1, the second one from 0. Then every answer is off by exactly one. Write both functions into one test program, and check `decode(encode(x)) == x` for all small `x`.

> [!watch] Carrying knowledge from test to test
> In the first run you note "test 3 has the secret 7". In the second one the tests come in another order, and test 3 is another one. Everything the second run needs must be in the message itself.

> [!watch] Overflow in binomials
> `C(64, 32)` is about `1.8 · 10^18` and still fits. `C(68, 34)` does not. Cap the values at the limit of `x`.

> [!watch] Sending something that is not allowed
> The message must be a tree, but your edges contain a ring. The judge stops the first run, and you search for the error in the second. Check your own output with asserts: right number of edges, all connected, all labels in range.

> [!watch] Hiding the wrong one of the two cards
> Two cards of one suit are 9 steps apart if you count forward from the shown one. With three other cards you can say only 1 to 6. Counted from the other card, the distance is `13 − 9 = 4`. So show the other one.

### Check yourself

**1. Compute by hand.** Which set of 2 numbers from 0 to 3 has the number 4?

<details class="answer">
<summary>Answer</summary>

`C(3, 2) = 3 ≤ 4`: take 3, the rest is 1. `C(1, 1) = 1 ≤ 1`: take 1. The set is {1, 3}.

</details>

**2. Predict.** You may send a permutation of 10 elements. How many bits fit?

<details class="answer">
<summary>Answer</summary>

`10! = 3,628,800`, so 21 full bits.

</details>

**3. True or false.** If there are as many messages as secrets, a code always exists.

<details class="answer">
<summary>Answer</summary>

Only if every secret may use every message. If each secret allows only certain messages, as with the cards, you need Hall's condition.

</details>

**4. Find the bug.** The magician always names a card that is one step too far.

<details class="answer">
<summary>Answer</summary>

One run counts the orders from 0 and the other from 1. The first order must mean one step.

</details>

**5. Explain it back.** Why is "depth modulo 3" enough to find the parent, but "depth modulo 2" is not?

<details class="answer">
<summary>Answer</summary>

The neighbours of a vertex with depth `d` have the depths `d - 1` and `d + 1`. Modulo 3 these are different, modulo 2 they are the same.

</details>

**6. What changes if.** one of the 20 numbers of the simple bit code gets lost on the way?

<details class="answer">
<summary>Answer</summary>

One pair `2i, 2i + 1` is missing, so you know **which** bit is lost. One further parity bit over all bits then tells its value.

</details>

**7. Estimate.** How many hands must a local test try to be convincing for the card trick?

<details class="answer">
<summary>Answer</summary>

All of them: 2.6 million hands, each with a few steps. A full test runs in about a second, so there is no reason to use samples.

</details>

### Change one thing

The audience, not the assistant, chooses which of the five cards is hidden. Predict whether the trick survives.

It does not. The assistant can only choose the order of four given cards: `4! = 24` messages for 48 possible cards. Half of the information is missing. The freedom to choose was the point.

### Quick recap

- Two runs share only the output. Count secrets and possible outputs first.
- Numbering a set: greedy with binomials, decode by adding them.
- The choice of what you hide or send carries information too.
- Send only what the later questions can distinguish.
- Test encode and decode together, with the worst disturbance that the statement allows.
