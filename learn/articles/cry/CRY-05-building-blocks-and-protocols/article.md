## The 60-second version

A protocol is agreed steps between parties, some of whom may cheat. Shared keys are fast but must be delivered. One-way functions make public keys possible. Real systems wrap a session key with a public key. Signatures prove authorship but can be replayed. Combining signing and encryption needs care.

## Use this when

You design or review any exchange of messages: logins, payments, receipts.

**Not this topic:** making keys trustworthy is a later subject of its own.

### Who checks the receipt?

A school wants a private way for students to submit essays and a way for each student to prove a submission arrived. Would encrypting the essay answer both needs?

Encryption helps keep the essay private. A receipt must come from the school after it accepts the submission and must identify the particular essay. The protocol specifies who sends each message, which checks happen and when the school can issue that receipt. A building block provides one capability within that conversation.

## When you're stuck on a problem like this

For every message ask: who could have sent it, who can read it, is it fresh, who is it meant for, and what do I do if the other side stops?

<details class="answer">
<summary>Both sides agree on a message format. Have they agreed on a protocol yet?</summary>

They still need rules for when each message is valid. An acceptance letter makes sense after an application. The same letter arriving before anyone applies raises a question that the format alone cannot settle.
</details>

## Cheat card

| danger | repair |
|---|---|
| replay | counter or number used once |
| swapped public key | verify who owns it |
| guessed plaintext | randomised padding |
| resend attack | separate keys, names inside signatures |
