## The 60-second version

A **MAC** is a tag computed from a message and a secret key. Without the key nobody can make a valid tag, so changes are noticed. Use **HMAC** or KMAC, compare in constant time and add a counter against replays. A MAC is not a signature: both ends can make it.

![Sender computes a tag from key and message, receiver recomputes it and compares.](img/idea.svg)

## Use this when

A server must trust data it gave away, or two parties with a shared key must detect tampering.

**Not this topic:** proof to a third person needs signatures.

### Who could have made this tag?

Two departments share a secret key and use it to authenticate reports. A report arrives with a valid message authentication code. Can an independent reviewer conclude which department wrote it?

Either department has the key needed to create a valid tag. The receiver can check that the report is consistent with someone who holds that key. Settling a dispute about which holder sent it needs additional evidence. This is why the identity of every key holder matters when describing what verification proves.

## When you're stuck on a problem like this

Ask what exactly is tagged, whether the encoding is unambiguous, how the tag is compared and what stops a replay.

<details class="answer">
<summary>Why is a valid tag on yesterday's report insufficient evidence that it is today's report?</summary>

An authentic report can be old. The receiver needs a freshness rule, such as checking a date that is covered by the tag against the expected reporting period. Authenticity alone does not assign a message to today.
</details>

## Cheat card

| use | choose |
|---|---|
| general | HMAC-SHA-256 |
| with SHA-3 | KMAC |
| with a block cipher | CMAC |
| never | hash(key + message) on SHA-2 |
