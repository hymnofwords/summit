## The 60-second version

Primes are easy to make: pick a random number and test it. Factoring their product and undoing a power (**discrete logarithm**) are hard, with no proof that they must be. The best general attacks are far faster than trying everything, which is why public keys are long.

![Multiplying primes and raising to powers are easy, while factoring and logarithms are hard.](img/idea.svg)

## Use this when

You choose RSA or Diffie–Hellman sizes, or meet a group with a suspicious order.

**Not this topic:** the groups themselves are [[CRY-06]].

### What a prime describes

Arrange thirteen tiles into a rectangle using every tile. The only whole-number side lengths are one and thirteen. With twelve tiles you can also make three rows of four. What property changed?

A prime has precisely two positive divisors. The rectangle picture explains why one is a special case. A single tile has just one positive divisor, so it belongs to neither the prime nor the composite category. Keep this definition separate from the role a particular number plays in a cryptographic standard.

## When you're stuck on a problem like this

Ask whether something is small or smooth: a factor, p-1, the group order. Each gives a shortcut.

<details class="answer">
<summary>Why does the rectangle trick need to count divisors rather than drawings?</summary>

Turning a two-by-three rectangle around creates a different drawing using the same factors. For six tiles the distinct positive divisors are one, two, three and six. A prime has exactly two distinct positive divisors.
</details>

## Cheat card

| problem | attack on general input |
|---|---|
| factoring | number field sieve |
| discrete log mod p | number field sieve variant |
| discrete log in a generic group | about square root of the order |
