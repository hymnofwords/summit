## The 60-second version

Points on a curve $y^2 = x^3 + ax + b$ modulo a prime can be added, and form a group. Computing $kP$ is easy; finding $k$ is hard, with no sub-exponential attack known for good curves. So keys are short: 256 bits for 128-bit security.

![Adding a base point to itself many times is easy, finding how many times is hard.](img/idea.svg)

## Use this when

You meet ECDH, X25519, P-256 or secp256k1.

**Not this topic:** signatures on curves are [[PUB-05]].

### Why a point can fit in a file

A diagram shows a smooth curve stretching across a page, yet a public key is stored as a short sequence of bytes. How can a file hold the entire curve?

The participants already agree on a named curve and its rules. The key represents a particular point using a specified encoding. Think of sending a location to a friend who already owns the same map. The coordinates become meaningful because both people agree on the map and how to read them.

## When you're stuck on a problem like this

Ask: which curve, are received points checked, is the scalar handled in constant time. If any answer is unknown, use a library that settles it for you. Note which side chooses the curve, too.

<details class="answer">
<summary>Why should a diagram of a curve identify the coordinate system?</summary>

A pair of numbers only locates a point under agreed rules. A smooth classroom sketch helps with intuition, while a finite-field diagram uses a discrete set of allowed coordinates. The axes alone cannot explain the arithmetic.
</details>

## Cheat card

| curve | use |
|---|---|
| X25519 | key exchange, default choice |
| P-256 | certificates, standards |
| secp256k1 | Bitcoin |
