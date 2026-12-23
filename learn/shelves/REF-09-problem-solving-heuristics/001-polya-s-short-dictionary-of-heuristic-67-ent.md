---
id: REF-09.001
title: "Pólya's dictionary of problem solving"
level: L2
book: POLYA
---

Part III of *How to Solve It* contains 67 short entries, sorted by the alphabet. Here they are grouped by **when** you need them, each with its core and, where it fits, its meaning for programming problems. The method itself: [[ADH-01]] and [[IDX-stuck]].

### Understanding the problem

| Entry | Core | In a contest |
|---|---|---|
| What is the unknown? | Name exactly what is asked. | A number, yes or no, or an object? |
| Condition | What links the data and the unknown? | Copy each condition as a line of its own. |
| Separate the various parts of the condition | Take one part at a time. | Drop one limit and solve the rest. |
| Is it possible to satisfy the condition? | Enough, too little, too much, contradictory? | When is the answer −1? |
| Contradictory; Redundant | Conditions that exclude each other; superfluous ones. | A superfluous one is a hint in contests: why was it stated? |
| Did you use all the data? | Something unused is suspicious. | `k ≤ 10`, "the sum is even", "the tree is binary" |
| Draw a figure; Figures | Draw, also for problems without geometry. | Graph, number line, table |
| Notation | Short, clear, without double meanings. | The same names on paper and in the code |
| Definition | Replace a word by its meaning. | "Palindrome": `s[i] = s[n−1−i]` |
| Terms, old and new | A new name can carry an idea. | "Call an element *bad* if …" |
| Setting up equations | Translate sentence by sentence into symbols. | A state and a transition |

### Finding a plan

| Entry | Core | In a contest |
|---|---|---|
| Look at the unknown | Do you know a problem with the same unknown? | "Largest rectangle": stack |
| Have you seen it before? | In the same or a slightly different form? | Your list of patterns |
| Do you know a related problem? | Which one has something in common? | |
| Here is a problem related to yours and solved before | Can you use its result or its method? | Reduce to it |
| Could you restate the problem? | Say it differently. | From swaps to inversions |
| Could you derive something useful from the data? | Go forwards from what is given. | Prefix sums, sorting |
| Analogy | Similar relations in another field. | From a row to a tree |
| Generalization | The more general problem can be easier. | "For every `k`" in place of one |
| Inventor's paradox | The bolder plan may have the better chance. | A stronger claim for the induction |
| Specialization | Look at a special case. | `n = 2`, a path, all equal |
| Variation of the problem | Change it until it touches something known. | |
| Decomposing and recombining | Take it apart and put it together anew. | Per digit, per edge, per colour |
| Auxiliary elements | Add something: a line, an unknown. | A super source, a dummy element |
| Auxiliary problem | Solve another one first, because it helps. | The decision version for binary search |
| If you cannot solve the proposed problem | Solve a related one: a part, a special case, a more general one. | Subtasks |
| Working backwards | Begin at the goal. | The last step; undo the operations |
| Symmetry | Treat equal things equally. | Without loss of generality; reflect |
| Induction and mathematical induction | Observe small cases, guess, prove. | A brute-force table |
| Pappus | Going back from the goal (analysis), then forwards (synthesis). | Think backwards, write forwards |

### Judging and carrying out

| Entry | Core | In a contest |
|---|---|---|
| Carrying out | Check every step while going. | Small functions, tested one by one |
| Examine your guess | Guesses are allowed, untested ones are not. | A stress test |
| Signs of progress | Which signs say that you are getting closer? | All limits are used, complexity fits |
| Heuristic reasoning | Plausible reasons lead to the idea, but are no proof. | "It is probably monotone": test |
| Reductio ad absurdum and indirect proof | Assume the opposite. | Exchange argument |
| Lemma | A helper statement. | Prove it on its own |
| Corollary | What follows for free. | |
| Why proofs? | They connect and show why. | They find the wrong greedy method before the judge does |
| Test by dimension | Do the units fit? | Edges are not added to vertices |
| Can you check the result? | With a special case, another way, an estimate. | Border values |
| Can you derive the result differently? | Two ways see more than one. | |
| Can you use the result? | For another problem? | A line for your list |

### About people and work

| Entry | Core |
|---|---|
| Bright idea | The sudden thought. It can be prepared, but not forced. |
| Subconscious work | After a serious attempt, a break often brings the idea. Without the attempt, it does not. |
| Determination, hope, success | Whoever gives up early finds nothing. Solving is also a matter of will. |
| Diagnosis | Find out exactly **where** you fail. |
| Progress and achievement | How the picture of the problem changes while one works. |
| Heuristic; Modern heuristic | The study of finding, not of proving. |
| Rules of discovery | First: be clever and lucky. Second: sit tight and wait until a clever thought comes. |
| Rules of style | First: have something to say. Second: do not say two things at the same time. |
| Rules of teaching | First: know what you teach. Second: know a little more than that. |
| Routine problem | Only inserting into a known method. Necessary, but not enough. |
| Problems to find, problems to prove | Two kinds with different main parts: unknown, data, condition; or assumption and conclusion. |
| Practical problems | Unknowns and conditions are less sharp than in mathematics. |
| Puzzles | They train the same questions. |
| Pedantry and mastery | Apply rules by judgement, not by the letter. |
| Wisdom of proverbs | "Look before you leap", "well begun is half done". |
| The intelligent problem-solver; the intelligent reader | One asks oneself questions. The other wants to see why each step is taken. |
| The future mathematician; the traditional mathematics professor | On learning by own problems, and on the absent-minded cliché. |
| Bolzano; Descartes; Leibnitz | Three who thought about the art of discovery. |

### Worked example: a problem by way of five entries

"Given `n` numbers, find two whose sum is nearest to 0."

- *What is the unknown?* A pair. *Is there a related problem?* "Two with the sum exactly 0": sorting or a hash map.
- *Could you restate it?* For each `a`, look for the number nearest to `−a`. That is a binary search in sorted order.
- *Did you use all the data?* The order did not matter: so sorting is allowed.
- *Can you derive it differently?* Two pointers from both ends: if the sum is negative, move the left one.
- *Can you check?* For −5, 2, 4, 7: −5 + 4 = −1 is the nearest. The pointers: −5 + 7 = 2, right one back: −5 + 4 = −1, left one on: 2 + 4 = 6 ✓.

> [!watch] Going through the list as a ritual
> Pólya himself warns against this. Choose the question that fits the place where you are stuck.
