## The 60-second version

DES encrypts 64-bit blocks with a 56-bit key in 16 rounds of a **Feistel** structure. Its design held up remarkably well. Its key is far too short, and it is withdrawn. It is still the clearest cipher to study.

![The right half and a round key go through a function and are XORed into the left half, then the halves swap.](img/idea.svg)

## Use this when

You meet old systems, triple DES, or want to see how rounds, S-boxes and key schedules work.

**Not this topic:** the cipher to use today is [[SYM-03]].

### Why the diagram has sixteen similar rows

Read a DES diagram as a time sequence. Put a finger on the block at the top and follow it through one round. What becomes the starting point for the second round?

The first round's output becomes the second round's input. The rows depict successive states of one block, so sixteen rows still produce a single output block. The labels entering from the side describe round-specific key material. Separating the data path from the key labels makes the historical diagram easier to read.

## When you're stuck on a problem like this

1. Check the key size first: 56 bits is searchable.
2. Watch for weak keys and reused keys.
3. Old data only: never encrypt new data with DES or triple DES.

<details class="answer">
<summary>One DES diagram labels a key with 64 bits and another with 56. How can both be describing the same format?</summary>

The historical representation includes eight parity bits, one per byte. Counting all the stored bits gives 64. Counting the bits used as key material gives 56. The diagrams count different fields.
</details>

## Cheat card

| item | value |
|---|---|
| block | 64 bits |
| key | 56 bits (64 with parity) |
| rounds | 16 |
| status | withdrawn |
