## The 60-second version

Public-key methods work with remainders. In a prime modulus every non-zero number has an inverse. Powers cycle, so exponents can be reduced. A **generator** visits every non-zero element. With two primes, the Chinese remainder theorem splits work in two. Bytes form a field of their own.

![Remainders lead to groups, groups with two operations give fields.](img/idea.svg)

## Use this when

A lesson on keys, signatures or AES uses "mod p", a generator or GF(2^8).

**Not this topic:** the number theory basics are in [[NT-03]].

### When two clock readings agree

It is nine o'clock. Advance seven hours and the hand lands on four. Advance nineteen hours from nine and it also lands on four. What information did the dial keep?

The dial records the remainder after complete turns. Sixteen and twenty-eight both leave four after removing groups of twelve. Their difference is exactly one full turn. When you see a congruence, picture two journeys that end on the same mark even though their lengths differ.

## When you're stuck on a problem like this

Try a tiny modulus such as 11 or 23 and list everything. Patterns show before the proof.

<details class="answer">
<summary>A clock reads two. Where was the hand five hours earlier?</summary>

Move back two hours to twelve and three more to nine. To check, move forward five from nine. You land on two again. Moving around the dial gives subtraction a meaning even when you pass zero.
</details>

## Cheat card

| fact | formula |
|---|---|
| Fermat | $a^{p-1} \equiv 1 \pmod p$ |
| Euler | $a^{\varphi(n)} \equiv 1$ when gcd(a, n) = 1 |
| RSA-type modulus | $\varphi(pq) = (p-1)(q-1)$ |
| square test | $a^{(p-1)/2}$ is 1 or -1 |
