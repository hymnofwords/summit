## The 60-second version

A stream cipher stretches a short key into a long **keystream** and XORs it with the message. It imitates the one-time pad. It is only as good as the generator, and a keystream must never be used twice. Simple generators (linear congruential, linear shift registers) look random and are fully predictable.

![A short key starts a generator, whose keystream is XORed with the plaintext.](img/idea.svg)

## Use this when

You meet keystreams, shift registers or "random" numbers used as secrets.

**Not this topic:** block ciphers used as stream ciphers are in [[SYM-04]].

### Keeping two streams in step

Imagine two readers following matching numbered pages in separate copies of a book. Each message tells the recipient which page to use. Why does position matter as much as owning the right book?

A stream cipher produces a sequence of values. The receiver needs the matching part of the sequence to recover the intended bytes. A shift register is one historical way of keeping state that advances at each step. The book picture illustrates synchronisation only. A real encryption library handles the sequence internally.

## When you're stuck on a problem like this

1. Is a keystream reused? XOR the two ciphertexts.
2. Is the generator linear? Collect outputs and solve for its parameters.
3. Is there any message seal? A flipped ciphertext bit flips the plaintext bit.

<details class="answer">
<summary>A player pauses an encrypted recording. What does the word position refer to when it resumes?</summary>

The playback time identifies a point in the media. The encryption format needs to identify the corresponding protected chunk and its state. Compression can make equal durations occupy quite different numbers of bytes.
</details>

## Cheat card

| generator | break |
|---|---|
| linear congruential | a few outputs give the parameters |
| n-bit shift register | 2n bits give the taps |
| reused keystream | XOR cancels it |
