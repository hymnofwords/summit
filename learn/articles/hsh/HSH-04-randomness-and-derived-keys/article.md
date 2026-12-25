## The 60-second version

Every key depends on numbers nobody can guess. Ask the **operating system** (`secrets` in Python). Passing statistical tests does not make numbers secret. Derive separate keys for separate jobs with **HKDF**.

![Noise is mixed into a seed, a generator stretches it, and a derivation function makes separate keys.](img/idea.svg)

## Use this when

Code creates keys, tokens, nonces or reset links.

**Not this topic:** password storage needs slow functions, covered later.

### Why give each key a label?

An application needs separate keys for saved notes and saved pictures. Both come from one protected master secret. How can a student reading the design tell which output belongs to which purpose?

A key derivation function can take a context label alongside the secret. Distinct labels such as notes and pictures identify separate uses while letting the application reproduce each key when needed. The labels can be public. The original secret supplies the unpredictability, and the labels keep the roles distinct.

## When you're stuck on a problem like this

For each secret ask: where did its unpredictability come from, and how many possibilities are there really? Count the guesses an attacker needs, not the length of the string. A long token made from a small seed is still weak.

<details class="answer">
<summary>If a derivation function is deterministic, how can two devices get the same output without sending that output?</summary>

Give them the same secret input, agreed context and identical parameters. Each repeats the same computation locally. Determinism explains why the results agree. The source of the initial shared secret is a separate part of the design.
</details>

## Cheat card

| need | use |
|---|---|
| key or token | secrets.token_bytes |
| several keys from one | HKDF with distinct labels |
| never | random module, time or process id as seed |
