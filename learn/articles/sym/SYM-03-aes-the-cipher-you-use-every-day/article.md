## The 60-second version

AES encrypts 16-byte blocks with a key of 128, 192 or 256 bits, in 10, 12 or 14 rounds. Each round substitutes bytes, shifts rows, mixes columns and XORs a round key. It is the standard block cipher. Use it through a library, inside an authenticated mode.

![A 4 by 4 block passes through substitution, row shifts, column mixing and a key XOR.](img/idea.svg)

## Use this when

You need to understand or choose symmetric encryption.

**Not this topic:** encrypting more than one block is [[SYM-04]].

### What does the 256 describe?

You see AES-256 next to a diagram with sixteen byte-sized squares. Sixteen bytes make 128 bits. Did the illustrator leave out half the picture?

The squares represent the data block. AES always works on a block of sixteen bytes. The 256 tells you the size of the key, which is 32 bytes in this variant. Imagine labelling two trays, one for the data being transformed and one for key material. Only the second tray changes size across AES variants.

## When you're stuck on a problem like this

A block cipher handles one block only. Ask which mode wraps it, how the nonce is chosen and what checks integrity.

<details class="answer">
<summary>How many complete AES data blocks fit in 48 bytes before any mode-specific processing?</summary>

Three. Each block holds sixteen bytes, so mark boundaries after bytes sixteen, thirty-two and forty-eight. Switching from AES-128 to AES-256 changes the key length and leaves all three boundaries in place.
</details>

## Cheat card

| key | rounds |
|---|---|
| 128 | 10 |
| 192 | 12 |
| 256 | 14 |
