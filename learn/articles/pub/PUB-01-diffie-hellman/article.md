## The 60-second version

Alice sends $g^a$, Bob sends $g^b$, both compute $g^{ab}$. A listener cannot. An **active** attacker can, unless the values are authenticated. Use a standard group or curve, check received values, derive keys with a KDF and use fresh secrets for forward secrecy.

![Each side sends a public value and both compute the same shared secret.](img/idea.svg)

## Use this when

Two parties need a fresh key over a public channel.

**Not this topic:** the curve version is [[PUB-03]].

### Where did the shared key travel?

Two devices run a key agreement protocol. You read the transcript and see a public contribution from each side but no message labelled shared key. Is the transcript missing a step?

Each device combines its private contribution with the public contribution it received. The design lets both reach matching secret material locally. A key derivation step then produces usable keys. There is still a separate question about whose contribution arrived. An authenticated protocol connects that exchange to the intended peer.

## When you're stuck on a problem like this

Ask who signed the public values, which group, and whether received values are checked. Then ask how long each secret lives and what is done with the shared number.

<details class="answer">
<summary>Why might two people compare a short verification code after their devices have already agreed on keys?</summary>

The devices have established a conversation. Comparing the code through an independently trusted channel can help connect that conversation to the intended people. The comparison is meaningful only if both people follow the verification procedure.
</details>

## Cheat card

| danger | defence |
|---|---|
| man in the middle | signatures or certificates |
| weak shared prime | standard 2048-bit or larger group |
| small subgroup | safe prime and value checks |
| later key theft | temporary secrets |
