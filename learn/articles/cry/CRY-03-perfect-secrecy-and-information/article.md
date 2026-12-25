## The 60-second version

A random key as long as the message, used once, is unbreakable. Used twice, it falls. Entropy counts real uncertainty. Short keys can never be perfectly secret, so practical ciphers aim to be too expensive to break, using confusion and diffusion.

## Use this when

Someone claims unbreakable encryption, or you need to judge how much secrecy a key or password holds.

**Not this topic:** the cost of searching keys is in [[CRY-04]].

### What would learning nothing mean?

Before an envelope arrives, you think there is a three-in-four chance that a picnic will go ahead. You see the encrypted announcement. Under perfect secrecy, what should your estimate be now?

It should still be three in four, assuming the ciphertext is your only new evidence. Perfect secrecy preserves the probabilities you started with. It does not turn every answer into a fifty-fifty guess. Seeing the organisers carry umbrellas would be new evidence from a different source.

## When you're stuck on a problem like this

1. Is the key truly random, as long as the message and used once? If not, it is not a pad.
2. Is any keystream reused? XOR the ciphertexts.
3. How was the secret chosen? That decides its entropy.

<details class="answer">
<summary>A fair coin decides whether a message says yes or no. How often should the better guess succeed after seeing a perfectly secret ciphertext?</summary>

Half the time in the long run. Neither outcome was more likely before the message arrived, and the ciphertext leaves those probabilities unchanged. A lucky streak over a few trials would still be possible.
</details>

## Cheat card

| idea | rule |
|---|---|
| pad reuse | key cancels |
| entropy | $\log_2$ of equally likely choices |
| perfect secrecy | keys at least as many as messages |
| unicity distance | key bits divided by redundancy |
