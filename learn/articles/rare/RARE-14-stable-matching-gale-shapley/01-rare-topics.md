---
id: RARE-14.01
title: "Proposals, rejections and stable pairs"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["Rare topics"]
---

> [!story]
> Three trainees and three laboratory supervisors are choosing one-to-one placements. Every trainee has a strict preference list over the supervisors, and every supervisor ranks the trainees. A placement can look complete while still containing a trainee and supervisor who each prefer one another to their assigned partners. They would both have an incentive to abandon their placements. Can we guarantee a placement with no such pair?

### The picture

> [!picture]
> Every proposer advances down a preference list. A receiver tentatively holds the best proposal seen so far and rejects inferior ones. A rejected proposer advances to their next receiver. No receiver ever trades down.
>
> | In the situation | In the method |
> |---|---|
> | Trainees | Proposing group A |
> | Supervisors | Receiving group B |
> | Tentative placement | Held proposal |
> | Rejection | Advance next-proposal pointer |
> | Two people preferring each other | Blocking pair |
> | Complete placement without blockers | Stable matching |

![Three proposers issuing proposals and receivers keeping their best current offer.](img/01.svg)

### The idea in plain words

A bipartite matching chooses pairs such that no vertex belongs to more than one pair. In stable matching, both sides also have preferences. For the classical problem, each side contains n participants. Every proposer has a complete strict ranking of the receivers, and every receiver has a complete strict ranking of the proposers. Complete means everyone on the other side is an acceptable option; strict means there are no ties.

A perfect matching assigns exactly one receiver to every proposer and exactly one proposer to every receiver. If a participant a from group A and participant b from group B are not matched to each other, but a prefers b to its current partner and b prefers a to its current partner, the pair (a,b) is called a **blocking pair**. A matching is stable precisely when it has no blocking pair.

Stability concerns mutual improvement. A participant may prefer someone else to their current partner, but this does not cause instability if the other person prefers their own current partner. It is perfectly possible to have a stable outcome in which some participants receive low-ranked choices.

The Gale–Shapley algorithm, also called deferred acceptance, uses tentative engagements. Pick a currently unmatched proposer. They propose to the highest-ranked receiver they have not yet tried. If the receiver holds nobody, they accept the tentative proposal. If they already hold someone, they compare the new proposer with the currently held one. They retain the more preferred proposer and reject the other. The rejected proposer becomes free and can continue proposing.

This procedure has two monotonic properties. Proposers move down their lists, never repeating a proposal. Receivers' held partners improve whenever a change occurs. These properties allow us to show that the algorithm terminates, finds a perfect matching and produces no blocking pair.

### A tiny example by hand

Use proposers A0,A1,A2 and receivers B0,B1,B2. Each row lists choices from best to worst.

| Proposer | Preference order |
|---|---|
| A0 | B0, B1, B2 |
| A1 | B0, B2, B1 |
| A2 | B1, B0, B2 |

| Receiver | Preference order |
|---|---|
| B0 | A1, A0, A2 |
| B1 | A0, A2, A1 |
| B2 | A2, A1, A0 |

Initially everyone is unmatched. A0 proposes to B0, who holds A0. A1 also proposes to B0. B0 prefers A1, so B0 holds A1 and releases A0. A2 proposes to B1, who holds A2. A0 now proposes to its second choice, B1. B1 prefers A0 to A2, so B1 releases A2. A2 has already tried B1 and now tries B0. B0 prefers A1 and rejects A2. Finally A2 proposes to B2, who is free.

| Event | New proposal | Receiver decision |
|---|---|---|
| 1 | A0–B0 | Hold A0 |
| 2 | A1–B0 | Keep A1, release A0 |
| 3 | A2–B1 | Hold A2 |
| 4 | A0–B1 | Keep A0, release A2 |
| 5 | A2–B0 | Keep A1, reject A2 |
| 6 | A2–B2 | Hold A2 |

The final pairs are A0–B1, A1–B0 and A2–B2.

> [!pause] A2 prefers both B1 and B0 to its final assignment B2. Can either form a blocking pair with A2?

Check the receiver preferences. B1 holds A0 and ranks A0 above A2. B0 holds A1 and ranks A1 above A2. Neither wants to leave its current partner for A2. The pair cannot block unless both sides prefer the change.

### The precise version

Represent the proposer preferences as a matrix prefA[u][j], giving the receiver ID at rank j in the list of proposer u. The IDs range from zero to n-1 and each row is a permutation. Likewise prefB[v][j] gives the proposer at rank j in receiver v's list.

Comparing two proposers by searching a receiver's preference row each time would take O(n) time per comparison. Build an inverse ranking array rankB[v][u] giving the position of proposer u in receiver v's list. A smaller rank means more preferred. This preprocessing takes O(n²), and all future receiver comparisons cost O(1).

Maintain four data structures: mate[u], the receiver currently holding proposer u or -1; held[v], the proposer tentatively held by receiver v or -1; next[u], the index of the next receiver to whom u has not yet proposed; and a queue of free proposers. Initially mate and held are all -1, next is all zero, and all n proposers are in the queue.

While the free queue is nonempty, pop u. It proposes to prefA[u][next[u]] and increments next[u] by one. Call that receiver v and let old be held[v]. If old is -1, hold u at v and set mate[u]=v. If old exists and rankB[v][u]<rankB[v][old], replace old by u, set mate[u]=v, set mate[old]=-1 and enqueue old. Otherwise reject u and enqueue u again.

Every tentative engagement appears consistently in both arrays. Every free proposer occurs once in the free queue. Receivers that have once held a proposal never become free because replacements happen immediately. The complete-preferences assumption guarantees a queued proposer always has at least one untried receiver.

> [!picture]
> Imagine storing one bookmark in each proposer's preference list and one current name on each receiver's desk. A proposal advances the bookmark regardless of the receiver's decision. A receiver replaces the current name only if the new name ranks higher.
>
> | Physical item | Representation |
> |---|---|
> | Proposer's bookmark | next[u] |
> | Current placement | mate[u] |
> | Receiver's desk name | held[v] |
> | Ranking lookup | rankB[v][u] |
> | Waiting line | Queue of free proposers |

### Why it works

We need to prove termination, perfection and stability. The first follows from the proposer bookmarks. Every iteration performs a proposal to an untried receiver and advances a bookmark. There are n proposers with n possible receivers each, so at most n² proposals can occur. No proposal is repeated.

For perfection, suppose a free proposer u has exhausted its list. Every receiver must have received a proposal from u. Once a receiver receives a first proposal, that receiver always holds somebody thereafter. Therefore all n receivers now hold a proposer. Held proposers are distinct because a proposer can hold at most one engagement, so all n proposers are currently engaged. This contradicts that u is free. Hence whenever the queue contains a proposer, its next untried receiver exists. The loop terminates when all proposers are matched, and with equal group sizes all receivers must be matched too.

For stability, suppose that the final matching has a blocking pair (u,v). Proposer u prefers v to its final partner. Because u proposes down its list in decreasing preference, it must have proposed to v before reaching its final partner. At some point v rejected u or replaced u with a better-ranked proposer. A receiver's held partner only improves as proposals arrive, so v's final partner is preferred by v to u. That contradicts the definition of a blocking pair, which requires v to prefer u to its final partner. Therefore no blocking pair exists.

The proof also shows that the order in which free proposers are processed does not affect the validity of the result. The algorithm can use a queue, a stack or any selection rule as long as it continues processing free participants. For strict complete preferences, there is a much stronger property: all choices of scheduling give the same matching for a fixed proposing side.

### The proposer-optimal property

A receiver v is a feasible stable partner of proposer u if there exists at least one stable matching assigning u to v. Each proposer has a unique highest-ranked feasible stable partner because the rankings are strict and a stable matching exists.

The key lemma states that during deferred acceptance, no receiver ever rejects a proposer who is a feasible stable partner of that receiver.

Assume the lemma is false, and consider the first rejection of a pair (u,v) appearing in any stable matching. Receiver v rejects u in favour of some proposer t that it prefers. Choose a stable matching S in which u is paired with v. In S, t is paired with a different receiver w.

Proposer t has already proposed to v. If t preferred w to v, it would have proposed to w earlier and been rejected before reaching v. But (t,w) is a pair in the stable matching S, contradicting that (u,v) was the first rejection of a feasible stable pair. Therefore t prefers v to w, since t and v are not paired in S and the rankings are strict.

In S, v is paired with u and prefers t to u. Proposer t is paired with w and prefers v to w. Thus (t,v) blocks S. This contradiction proves the lemma.

Now fix any proposer u and its final partner v. If u had a better feasible stable partner w, it would have proposed to w and been rejected before proposing to v, contradicting the lemma. Because the final matching itself is stable, v is feasible. Thus every proposer receives its best feasible stable partner simultaneously.

There is no trade-off among proposers within the set of stable matchings: the algorithm reaches a stable matching giving each proposer their individual best feasible partner. That matching is unique for a fixed proposing side, so the result is independent of the free-proposer scheduling.

This is not the same as minimising the total sum of both sides' ranks, nor does it guarantee everyone's top choice. Stability and the side-specific extremal properties are the objective proved here.

### The receiver-pessimal property

Let M be the matching produced when A proposes. We have proved that every A participant receives its best feasible stable partner. Suppose some receiver v is matched to u in M but prefers u to another feasible stable partner t. There exists a stable matching S in which v is paired with t.

In S, proposer u is matched to some w different from v. By proposer optimality of M, u prefers v to w. By our assumption, v prefers u to t. Then (u,v) is a blocking pair in S, a contradiction. Hence v's partner in M is its worst feasible stable partner.

The same argument works with roles exchanged. Running deferred acceptance with B proposing gives each receiver its best feasible stable partner and each A participant its worst feasible stable partner.

This leads to a useful uniqueness test. Run the algorithm once with A proposing and once with B proposing. Convert the second result into the same A-to-B mapping. If the two matchings differ, both are stable and therefore the stable matching is not unique. If they agree, then each A participant's best and worst feasible stable partner are identical. Every stable matching must give that participant this same partner. Hence the stable matching is unique.

> [!pause] Can a stable matching be unique even if neither side receives all of its top choices?

Yes. Consider two proposers who both rank the same receiver first. At most one can get that receiver. If receiver preferences determine a unique stable solution, the other proposer necessarily receives a lower choice. Uniqueness concerns the set of stable assignments, not absolute rank satisfaction.

### A second example by hand

Take two proposers with A0: B0,B1 and A1: B1,B0. Let B0 prefer A1 to A0 and B1 prefer A0 to A1.

When A proposes, each proposes to its first choice. Both are accepted, giving M_A={A0–B0,A1–B1}. This outcome is stable because no proposer prefers another receiver. It gives both receivers their second choice.

When B proposes, each proposes to its first choice. B0 goes to A1, and B1 goes to A0. Both are accepted, giving M_B={A0–B1,A1–B0}. This is stable because no B participant prefers another proposer. It gives both A participants their second choice.

Both perfect matchings are stable, and the two runs find different outcomes. The proposing side therefore matters. It is a requirement of the problem statement, not a coding detail.

### What it costs

The input has 2n? preference entries. Inverse ranking construction takes O(n²) time and memory. Each of at most n² proposals takes constant time using the rank table, partner arrays and queue. Deferred acceptance therefore runs in O(n²) time, which is linear in the size of the complete preference input.

The arrays mate, held, next and the queue use O(n) memory beyond the input and inverse ranks. Checking a perfect matching for stability by scanning every possible pair takes O(n²). Running the algorithm from both sides still takes O(n²) time, with a larger constant.

If rankings are stored as integer IDs, n=2000 gives four million entries per preference matrix. Two input matrices and one inverse matrix consume about 48 MB of integer data, before vector overhead. Check memory restrictions when n is much larger. For incomplete lists, an implementation can store only acceptable pairs and process each proposal at most once; that variant needs explicit handling for unmatched participants and missing rankings.

### C++20 code

The first helper constructs receiver rankings. The main routine implements deferred acceptance for two equal-size groups with complete strict preferences. The mate and held arrays always agree for engaged participants.

{{code: RARE-14/stable.hpp region=ranks}}

{{code: RARE-14/stable.hpp region=deferred}}

When a receiver changes its held proposer, the displaced proposer must be marked free and returned to the queue. A stale mate value would make the final assignment inconsistent. Increment next[u] for every proposal, including accepted ones, so a later displaced proposer resumes after the last attempted receiver.

The stability verifier independently checks that the output is a perfect matching, then scans all possible blocking pairs. It first validates mate entries before indexing through them.

{{code: RARE-14/stable.hpp region=verify}}

For the uniqueness test, the reversed-role run returns a B-to-A mapping. Convert it to the A-to-B orientation before comparing, as below.

{{code: RARE-14/stable.hpp region=extremes}}

The inverse helper assumes its input is a valid permutation, which deferred acceptance guarantees under the specified complete-preference model.

### Example problem E1

**Stable placement allocation.** Given two groups of n participants, read n preference permutations for group A and n preference permutations for group B. Print the A-to-B stable matching that is optimal for the A participants among all stable matchings.

The algorithm follows the stated proposing side: use A as proposers and B as receivers. Build inverse B ranks, initialise everyone free and run deferred acceptance. Print mate[u] for u from zero to n-1.

A problem asking only for any stable matching could accept either stable extremum or another stable assignment. A problem asking for A-optimal must check that specific optimum. For small n, an independent exhaustive oracle enumerates every permutation of receiver IDs as a possible perfect matching. It tests each permutation for blocking pairs using both rank matrices. Among stable permutations, record the best rank obtained by each proposer. The algorithm's output must achieve every recorded best rank simultaneously.

### Example problem E2

**Does the placement have alternatives?** Given the same complete preferences, determine whether exactly one stable matching exists.

Run deferred acceptance with A proposing, then with B proposing. Invert the result of the second run. If the two A-to-B vectors are equal, output YES; otherwise output NO. The proposer-optimal and receiver-pessimal proofs establish this test without enumerating all stable matchings.

For a one-person placement there is only one possible assignment, so the answer is YES. The two-person hand example is a test whose expected answer is NO. A useful maximum-size test makes both groups rank their matching partners first, so both passes accept every first proposal. The result is certainly unique, because any different assignment would leave at least one pair who mutually prefer each other over their current partners.

### Where the picture breaks

The placement analogy assumes exactly one partner per participant, complete strict rankings, equal group sizes and no transfers or payments. College admission with capacities can use a related deferred-acceptance method, but each receiver's held set and rejection policy must be adapted. If preference lists contain ties or unacceptable pairs, define the stability notion and unmatched outcomes carefully. The proof above applies to the complete strict model.

### Mistakes and misconceptions

> [!watch] Treating a first "yes" as final
> B accepts A1, then A2 proposes, and B likes A2 more. If B may not change, A2 and B are a blocking pair, and the result is not stable. Every acceptance holds only until somebody better comes.

> [!watch] Starting the list again after a refusal
> A1 was refused by its first choice. If it begins again at the top, it proposes to the same one, is refused again, and the loop never ends. Keep a bookmark for each proposer that only moves forward.

> [!watch] Comparing ranks the wrong way round
> Rank 0 means "first choice". With the test `rank[new] > rank[old]` a receiver changes to somebody it likes **less**. The program still ends with pairs, but they are not stable. The smaller rank wins.

> [!watch] Forgetting the one who was replaced
> B leaves A1 for A2. If A1 is not put back into the queue, it stays without a partner at the end, and so does one receiver. Whenever a pair is broken, the old proposer is free again.

> [!watch] Calling one unhappy person a blocking pair
> A1 would rather have B2. But B2 prefers its own partner. Then nothing happens: a pair blocks only if **both** would gain. A test that looks at one side only rejects correct results.

> [!watch] Calling the result best for everybody
> A proposes, and each A gets the best partner possible in any stable solution. For the B side it is the **worst** possible one. If the statement wants the best for B, let B propose.

> [!watch] Comparing two lists that point in different directions
> The first run gives "B1 has A2", the second one "A2 has B1". As arrays, they look different although the pairs are the same. So you report "several solutions". Turn one of the two arrays round before comparing.

> [!watch] Lists that do not name everybody
> A1 accepts only B1, and B1 has somebody better. Then A1 stays alone, and that is right. A loop "until everybody has a partner" never ends here. Stop when no free person has anybody left on the list.

### Check yourself

What makes a pair a blocking pair?

<details class="answer">
<summary>Check both rankings.</summary>

They are not current partners, and each strictly prefers the other to their current partner.

</details>

Why are there at most n² proposals?

<details class="answer">
<summary>Look at the bookmark.</summary>

Each proposer asks each receiver at most once, because the bookmark never goes back.

</details>

Could an unmatched proposer exhaust a complete list?

<details class="answer">
<summary>Count holders.</summary>

No. Every receiver would then hold someone, accounting for all n distinct proposers.

</details>

Why does rejection prove a pair cannot block the final matching?

<details class="answer">
<summary>Follow the receiver's held choices.</summary>

Its held partner is always at least as preferred as the proposer it rejected, and only improves.

</details>

What does the first rejection lemma say?

<details class="answer">
<summary>Consider any stable matching.</summary>

A pair that occurs in **any** stable matching is never separated by a rejection. So every proposer who is rejected loses nothing they could have had in a stable solution.

</details>

How do we check uniqueness?

<details class="answer">
<summary>Compute both extremal outcomes.</summary>

Run each side as proposer, convert to the same orientation and compare.

</details>

If A-proposing and B-proposing results match, why can no intermediate matching differ?

<details class="answer">
<summary>Compare feasible partner extremes.</summary>

Every A participant has the same best and worst feasible partner, so every stable matching must assign that partner.

</details>

### Change one thing

Allow a college to accept q applicants instead of just one. Each college can tentatively hold up to its capacity and, when full, compare an arriving applicant with the least preferred held applicant. A better applicant replaces that worst held one. Applicants continue down their preference lists after rejection. With consistent strict preferences and the appropriate stability definition, this is the many-to-one deferred-acceptance framework. A heap can efficiently locate the weakest held applicant.

### Variants and extensions

Incomplete acceptable-partner lists require termination when a proposer has no untried acceptable receiver, leaving some participants unmatched. Ties introduce distinct notions of weak, strong and super-stability; the complete strict proofs cannot be transferred without checking the chosen definition. Stable roommates, where all participants are in one group, may have no stable perfect matching. Minimum-cost matching and maximum-cardinality bipartite matching have different objectives and are taught separately.

{{trace: RARE-14/01.trace.md}}

### Quick recap

Deferred acceptance repeatedly advances free proposers through their preferences while receivers hold their best proposal so far. Proposals never repeat and receivers never trade down. The complete strict model guarantees a perfect stable matching in O(n²) time. Each proposing participant receives its best feasible stable partner and each receiver its worst. Running both orientations determines whether the stable matching is unique.
