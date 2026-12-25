## The 60-second version

A protocol is secure only if every message proves what the receiver thinks it proves: **who** sent it, **for whom**, **for which run** and **when**. The classic failures are a missing name, a replayed old message and signing whatever one is sent. Do not design your own; learn these to read and check the ones you use.

![The verifier sends a fresh number and the claimant proves knowledge of a key over it.](img/idea.svg)

## Use this when

You review a login, a device pairing or a handshake of any kind.

**Not this topic:** the web's protocol is [[KEY-04]].

### A new conversation with an old friend

A friend calls from an unfamiliar number and suggests a private meeting place. You agree on the place, then realise you never checked who called. Which part of the conversation was missing?

Agreement tells you that both participants arrived at the same choice. Authentication links the other participant to the identity you expected. A secure exchange ties evidence of identity to this particular conversation. A familiar name on a screen alone cannot tell you who took part in agreeing on the session keys.

## When you're stuck on a problem like this

Write each message as an arrow. Beside it note what stops it being replayed, redirected or reflected back.

<details class="answer">
<summary>Why establish a new session when the same people meet again?</summary>

Identity can stay the same while each meeting has its own keys and lifetime. A session boundary helps each participant know which messages belong together and when the temporary state can be retired.
</details>

## Cheat card

| problem | repair |
|---|---|
| replay | nonce or timestamp |
| redirected message | include both names |
| reflection | include direction or role |
| signing oracle | structured, labelled challenges |
