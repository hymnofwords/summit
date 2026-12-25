## The 60-second version

An attacker who holds the device, or shares the machine, sees more than messages: time taken, power used, memory contents and the effects of glitches. Keep important keys in hardware that never releases them, write secret-handling code so its behaviour does not depend on the secret, and check results before releasing them.

![A computation gives its answer and also leaks time, power and faults.](img/idea.svg)

## Use this when

You decide where keys live, or review code that touches them.

**Not this topic:** how processors work is in [[ARC-01]].

### A key that can sign but cannot be copied

A school keeps its signing key inside a hardware module. A staff member asks the module to sign a certificate and receives a signature. Did the key leave the module?

The device can perform the operation internally and return only its result. Think of a stamp fixed to a desk. You take the stamped paper away while the stamp stays behind. The analogy has a limit. Real hardware also needs controls over who can request signatures and what information its operation exposes.

## When you're stuck on a problem like this

State what the attacker can touch: only the network, software on the same machine, or the device itself. Each needs a different defence.

<details class="answer">
<summary>A signing key cannot be exported. Why still record requests to use it?</summary>

Using a key and extracting it are separate capabilities. An audit record can help establish which authorised service requested a signature, when it happened and which approval process was followed.
</details>

## Cheat card

| leak or attack | defence |
|---|---|
| timing | constant-time code |
| power analysis | masking |
| faults | verify before output |
| memory reading | hardware keys, erase secrets |
