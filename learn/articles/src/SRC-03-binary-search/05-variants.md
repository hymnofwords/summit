---
id: SRC-03.05
title: "Variants: peaks, rotations, endless lists and prefixes"
level: L2
hard: false
prereqs: [SRC-03.03]
cues: ["peak of a mountain array", "maximum of a function that rises then falls", "rotated sorted array", "smallest element after rotation", "unknown array length", "unbounded or infinite list", "words starting with a prefix", "local minimum", "binary search without a sorted array"]
---
Every variant here uses the two-marker template of [[SRC-03.03]] without changing a line of the loop. The work is all in one place: finding a yes-or-no question whose answers go no … no yes … yes, and two walls you can trust. Each variant below shows the question, why it flips only once, the code, a trace, and the trap that breaks it.

### The peak of a mountain

**The situation.** A hiker records the altitude every kilometre along a trail that only climbs up to the summit and then only goes down. The readings are 2 5 9 14 11 7 3 1. Where is the summit? Scanning all the readings works, but with a million readings and many questions, you want O(log n).

**The question.** "Does the trail go **down** right after point i?", that is, a[i] > a[i + 1]. Before the summit every step goes up, so the answer is "no". From the summit on, every step goes down, so the answer is "yes". The summit is the first "yes".

**The walls.** lo = −1 is the usual imaginary "no". The last index, n − 1, has no point after it, so it counts as a "yes": either it is the summit itself, or the summit is earlier. Because hi starts at n − 1, every mid is below n − 1, so `a[mid + 1]` always exists.

{{code: SRC-03/variants.teach.cpp region=peak}}

A program that logs each round printed this for the trail above:

{{trace: SRC-03/peak.trace.md}}

Round 1 sees 14 followed by 11, going down, so the summit is at index 3 or before. Rounds 2 and 3 see the trail still climbing at indices 1 and 2. The markers meet at the summit, index 3.

Laaksonen uses the same idea to find the maximum of any function that first increases and then decreases [[book:CPH:44|(p. 34 printed)]]: search for the last x with f(x) < f(x + 1), and the maximum is at the next x. He adds the condition that matters most: two neighbouring values must never be equal.

> [!watch] Flat stretches on the mountain
> With equal neighbours, "going down after i?" no longer flips once. Smallest breaking case: 5 1 1 1, which falls and then stays flat. The answers are yes, no, no and then the "yes" wall, so the pattern is broken. The search returned index 3, holding 1, although the peak is index 0. On a flat stretch, one look cannot tell which side the peak is on.

### The smallest value in a rotated sorted array

**The situation.** A sorted list of distinct values was cut in two and the pieces swapped: 3 5 8 12 15 19 22 became 15 19 22 3 5 8 12. This happens with circular buffers, or with a sorted list of times that wraps past midnight. Where does the smallest value sit, which is where the original list started?

**The question.** "Is a[i] ≤ a[n − 1]?" The values before the drop all come from the top of the original list, so they are bigger than the last value: "no". From the smallest value to the end, every value is at most the last one: "yes". The smallest value is the first "yes".

**The walls.** lo = −1, and hi = n − 1, because a[n − 1] ≤ a[n − 1] is a sure "yes".

{{code: SRC-03/variants.teach.cpp region=rotmin}}

On 15 19 22 3 5 8 12 the program printed index 3, the value 3. On 1 2 3 4, which was never rotated, every answer is "yes", and it printed index 0, which is correct.

To **find a value** x in a rotated array, first find the smallest value at index k. The two pieces a[0..k − 1] and a[k..n − 1] are each sorted, so a normal binary search in the right piece finishes the job.

> [!watch] Repeated values in a rotated array
> With repeats, "a[i] ≤ a[n − 1]?" can say "yes" in the wrong part. Smallest breaking case: 2 2 2 1 2. The program returned index 0, holding 2, although the smallest value is the 1 at index 3. When the middle equals the last value, a look tells you nothing about which side the drop is on.

![Seven bars of a rotated list with the drop between 22 and 3](img/rotated.svg)

### A list with no known end

**The situation.** A sorted list is so long that you do not know its length, or it is a stream that keeps growing. You can ask for the value at any position, and you want the first value ≥ x. The template needs a "yes" wall, and you do not have one.

**The idea.** Skiena calls it one-sided binary search [[book:ADM:165|(p. 149 printed)]]. Look at positions 1, 2, 4, 8, 16, … until one of them is a "yes". The last "no" and that first "yes" are now real walls, and the usual template finishes between them.

{{code: SRC-03/variants.teach.cpp region=gallop}}

- `valueAt` stands for the endless list. Past the real data it answers with a huge value, which is "yes" for every x.
- In the doubling loop, lo is always a position that was asked and answered "no", and hi is the next position to try.
- When the doubling stops, both walls are real, checked answers, so the template is safe.

Here is the search for the first square ≥ 50 in a list of a million squares 1, 4, 9, 16, …, printed by a logging copy of the program:

{{trace: SRC-03/gallop.trace.md}}

The doubling asked about positions 1, 2, 4 and 8, and stopped at 81 ≥ 50. The template then needed two more looks between 4 and 8. That is 7 looks in total, and the length of the list played no part. A plain template over all million values could need 20.

**Why it is fast.** If the answer is at position p, the doubling stops after about log₂ p steps, and the window it leaves has about p / 2 positions, which takes about log₂ p more looks. Skiena counts at most 2 lg p comparisons. The teaching code counts its looks and checks them with `assert` against 2⌈log₂(p + 1)⌉ + 2, a bound in the same spirit for its 0-based counting. This one-sided search is best when the answer is likely to be near the start, or near where you already are.

### Words that start with a prefix

**The situation.** Your phone keeps contacts sorted. You type "car" and it shows car, card, care and cart. *Elements of Programming Interviews* asks the smaller question, whether a prefix p starts any word in a sorted list [[book:EPI:47|(p. 43 printed)]]. The bigger question is which words and how many.

**Why the words form one block.** Every word that starts with p is at least p. And any word that is at least p but does **not** start with p must differ from p at some letter inside p, with a bigger letter there. So it comes after every word that starts with p. In sorted order, the list goes: words smaller than p, then the words that start with p, then the rest.

**Two searches.** The block starts at the first word ≥ p, which is `lower_bound(p)`. To find where it ends, search the part from that point on with the question "does this word **not** start with p?", which goes no … no yes … yes there.

{{code: SRC-03/variants.teach.cpp region=prefix}}

For `ca, car, card, care, cart, cat` and prefix `car`, the first search returns 1. The second finds `cat` at index 5, so the matching block is `[1, 5)` and has four words. Index `first − 1` is only a marker. The word `ca` there would answer yes to “does this word lack the prefix?”, but the second search never tests it. Starting from the entire list would give yes, four no answers, then yes, which breaks the required order.

> [!watch] Ending the prefix block with upper_bound
> `upper_bound(p)` ends the block of words **equal** to p, not of words that **start** with p. Smallest breaking case: the same six words with p = car. `upper_bound("car") − lower_bound("car")` gave 1, counting only "car" itself and missing card, care and cart.

### A local minimum, with no sorting at all

**The situation.** The array is not sorted. You know only that it starts by going down, a[0] ≥ a[1]. *Elements of Programming Interviews* also assumes it ends by going up, a[n − 2] ≤ a[n − 1], and asks for a **local minimum**: an index whose value is at most each of its neighbours [[book:EPI:47|(p. 43 printed)]].

**The picture.** You walk across hilly land from west to east. The ground drops right after the western edge, so somewhere ahead there must be a valley floor: a spot with no lower ground on either side. Either the land rises again somewhere, and the lowest point before that rise is a valley floor, or it keeps falling to the eastern edge, and the edge itself is a low point.

**The promise.** The answers to "does the ground fall after i?" do **not** flip once here. The ground can rise and fall many times. The template still works, because it never needed a once-flipping question as such. It needed a promise about its two markers that every round keeps:
- at lo, the ground falls into lo + 1: a[lo] ≥ a[lo + 1];
- at hi, the ground does not fall any more: hi = n − 1, or a[hi] ≤ a[hi + 1].

With that promise, a valley floor always lies in lo + 1 .. hi. Check the middle: if the ground does not fall after mid, mid becomes the new hi; otherwise it becomes the new lo. When the markers are neighbours, a[hi − 1] ≥ a[hi] ≤ a[hi + 1], so hi is a local minimum.

{{code: SRC-03/localmin.teach.cpp region=localmin}}

On 9 7 8 6 2 5 4 1 3 10 the program found index 4, value 2. That array has other local minima too, the 7 at index 1 and the 1 at index 7. The search finds **a** local minimum in O(log n) looks, not the smallest value: that would need every element. The program then checked its answer on 10,000 random arrays, and every answer was a local minimum.

This is the deepest lesson of the template. It does not need a sorted array. It needs a statement about the two markers that is true at the start, that every round keeps, and that answers the question when the markers become neighbours.

> [!booknote] A sorted list hidden inside a tree
> Halim's book shows a sorted list where you might not look for one [[book:CP4-1:179|(p. 149 printed)]]. In a tree where every node holds a bigger value than its parent, the values along the path from the root down to any node are sorted. Walk the tree once, keep the current path in a vector, and every question about "the first ancestor with a value at least P" becomes a `lower_bound` on that vector. The tree articles come back to this idea.

### Check yourself

**1. Predict the output.**
Run the peak search on the trail 1 3 8 12 10 4. Give each mid, what it sees, and the answer.

<details class="answer">
<summary>Answer</summary>

lo = −1 and hi = 5 at the start. mid = 2: 8 then 12 is still rising, so lo = 2. mid = 3: 12 then 10 is falling, so hi = 3. The markers are neighbours, and the summit is index 3, the 12. Two looks were enough.

</details>

**2. Which variant fits?**
A sensor appends sorted timestamps to a log that never stops growing. You want the first reading at or after time T, and you can read any line by its number.

<details class="answer">
<summary>Answer</summary>

One-sided search. There is no known last line to use as a "yes" wall. Look at lines 1, 2, 4, 8, … until a timestamp is ≥ T, then run the template between the last "no" and that "yes". The cost depends on how far the answer is, not on how long the log is.

</details>

**3. True or false, with a reason.**
The rotated-array search gives the right answer even when the array was not rotated at all.

<details class="answer">
<summary>Answer</summary>

True. In a sorted array every value is at most the last one, so every answer is "yes". The search returns the first "yes", index 0, which holds the smallest value. The program printed 0 for 1 2 3 4.

</details>

**4. Find the bug.**
A one-sided search starts with `long long hi = 0;` and doubles it with `hi *= 2` until `valueAt(hi) >= x`. It works when the answer is 0 and hangs otherwise. Why?

<details class="answer">
<summary>Answer</summary>

0 doubled is still 0, so hi never moves. Start the doubling at 1, after checking position 0 on its own, as the teaching code does.

</details>
