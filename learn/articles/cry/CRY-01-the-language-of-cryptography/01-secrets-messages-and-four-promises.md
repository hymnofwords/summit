---
id: CRY-01.01
title: "Secrets, messages and four promises"
level: L0
hard: false
prereqs: []
cues: ["what is cryptography", "plaintext and ciphertext", "encrypt and decrypt", "confidentiality authentication integrity non-repudiation", "what does encryption protect against", "cryptography basics", "eavesdropper", "what is a protocol"]
---

> [!story] The note passed across a classroom
> You want to send a note to a friend at the far side of a room. Five people will pass it along. You fold it, but any of them can unfold it. You seal it with tape, and now you would at least notice if somebody had opened it. You sign it, so your friend knows it is from you. Each fix answers a different worry. Cryptography is the study of those worries, done properly, with mathematics in place of tape.

Every time you open a bank page, unlock a phone or send a message, something is doing this work for you. It happens so smoothly that it is easy to think of it as a single thing called "encryption". It is not a single thing. This lesson gives you the words for the separate jobs, so that you can say exactly what a system protects and what it leaves open.

### The cast and the words

Cryptography has a small cast that you will meet in every topic. By custom they have names that start with successive letters.

| name | role |
|---|---|
| Alice | wants to send something |
| Bob | should receive it |
| Eve | listens, but changes nothing |
| Mallory | listens, and can also change, add, delete and replay |

Eve is called a **passive** attacker and Mallory an **active** one. The difference matters more than any other in this subject. A scheme that keeps Eve out can be completely helpless against Mallory.

Four words describe the message itself.

- **Plaintext** is the message in readable form. It need not be text. A photograph, a song and a database are all plaintext here, because to a computer they are only bytes.
- **Ciphertext** is the disguised form.
- **Encryption** turns plaintext into ciphertext.
- **Decryption** turns ciphertext back into plaintext.

The science of making these disguises is **cryptography**. The science of seeing through them without permission is **cryptanalysis**. Both together are **cryptology**. In daily speech people say cryptography for all three, and you will too.

### The picture: the locked box

> [!picture] A box, a lock and a courier
> Alice puts a letter in a metal box, locks it and hands it to a courier. Bob has a copy of the key.
>
> | In the picture | In cryptography |
> |---|---|
> | the letter | **plaintext** |
> | the locked box | **ciphertext** |
> | turning the key to lock | **encryption** |
> | turning the key to open | **decryption** |
> | the key itself | the **key** |
> | a nosy courier | **Eve** |
> | a dishonest courier | **Mallory** |
>
> **Where the picture breaks.** A steel box stops the courier from changing the letter inside. Plain encryption usually does not. Flipping bits in ciphertext often flips bits in the plaintext after decryption, and nothing complains. Integrity is a separate job that needs its own tool.

![A message goes through encryption with a key to become ciphertext, travels past an eavesdropper, and is decrypted with a key at the other end.](img/flow.svg)

### Writing it down

Mathematicians give these things single letters. The message is $M$, or sometimes $P$ for plaintext. The ciphertext is $C$. Encryption is a function $E$ and decryption is a function $D$. With a key $K$ they read like this:

$$E_K(M) = C \qquad D_K(C) = M$$

The first says: encrypting the message under key $K$ gives the ciphertext. The second says: decrypting that ciphertext under the same key gives the message back. Putting them together gives the one rule that every encryption scheme must obey:

$$D_K(E_K(M)) = M$$

If this fails, even once in a billion messages, the scheme is not merely weak. It is broken, because your friend cannot read what you sent.

#### Example: a tiny cipher by hand

Take the letters A to Z as the numbers 0 to 25. To encrypt, add the key and keep the remainder after dividing by 26. To decrypt, subtract it.

With key 3 and the message MEET:

| letter | M | E | E | T |
|---|--:|--:|--:|--:|
| number | 12 | 4 | 4 | 19 |
| add 3 | 15 | 7 | 7 | 22 |
| letter | P | H | H | W |

The ciphertext is PHHW. Subtracting 3 from each number brings MEET back. This is the Caesar shift, and it is useless as protection. There are only 26 keys. It is still a fine first example, because every part is visible: a message, a key, a method, a way back.

Here is the same thing in Python.

```python
def shift(text, key):
    out = []
    for ch in text:
        out.append(chr((ord(ch) - ord('A') + key) % 26 + ord('A')))
    return ''.join(out)

secret = shift('MEET', 3)
print(secret)
print(shift(secret, -3))
```

```output
PHHW
MEET
```

This toy is for learning, not for protecting data. Real systems call a tested library.

### Four promises

Keeping a message unread is one job. There are others, and a system can do any one of them without doing the rest. The classic list has four.

**Confidentiality.** Only the intended people can read the content. Encryption serves this.

**Integrity.** If the message is altered on the way, the receiver can tell. A change might be made by a fault or by Mallory, and integrity tools catch both when designed for it.

**Authentication.** The receiver can tell who the message came from. Mallory cannot pass off their own message as Alice's.

**Non-repudiation.** The sender cannot later deny having sent it, in a way that convinces a third person such as a judge.

The last two sound alike, so look at the difference closely. Suppose Alice and Bob share one secret key, and Bob receives a message sealed with it. Bob knows that Alice sent it, because he did not and nobody else has the key. That is authentication. Now Bob takes it to a judge. Alice says, "Bob has the key too. He could have written it himself." The judge cannot tell. There is no non-repudiation. To get it you need a key that only Alice has, which is the idea behind digital signatures in [[CRY-01.03]].

> [!why] Why bother with four separate names
> Because real systems fail where somebody assumed one promise gave another. A program encrypts a bank transfer and believes it is safe. The amount can still be changed in transit, since encryption hid it but did not protect it. Naming each promise lets you ask of each one, "what provides this here?" If the answer is "nothing", you have found a hole.

#### Example: sorting everyday situations

Which promise is at stake in each case?

| situation | main promise |
|---|---|
| Sending your medical record to a doctor | confidentiality |
| Downloading an installer and checking it was not altered | integrity |
| A phone showing that a message really comes from your bank | authentication |
| Signing a lease online | non-repudiation |
| A car unlocking only for its own remote | authentication |
| A log file that must show if a line was removed | integrity |

Most real cases need several at once. A software update needs integrity and authentication, but it does not need confidentiality, since anyone may see it. A secret diary needs confidentiality and perhaps integrity, but nobody needs to prove who wrote it.

### What cryptography does not promise

The four promises leave a lot out, and it pays to know what.

- **Availability.** Nothing here stops Mallory from cutting the cable or jamming the radio. That is a different part of security, met in [[SEC-01]].
- **Hiding that you communicate.** Encryption hides what you said. It does not hide that you said something, to whom, when or how much. This side information is called **metadata**, and it can be very revealing.
- **Protecting the ends.** If the computer that decrypts the message is infected, the attacker reads it after decryption, however good the mathematics was.
- **Stopping you being tricked.** A perfectly encrypted conversation with a fraudster is still a conversation with a fraudster.

#### Example: what the café sees

You use a website over an encrypted connection in a café. An eavesdropper on the wireless cannot read the page or your password. They can still see which server you connected to, how long you stayed and roughly how much data moved. If the server's name is "a-clinic-for-some-condition", that alone says something. Confidentiality of content is not the same as privacy.

### From tools to protocols

A single promise is delivered by a single tool. Real life needs many steps. You connect to a website: first agree a key, then check who the server is, then send data with integrity and confidentiality, then close properly. A list of agreed steps between two or more parties is a **protocol**.

The protocol is what actually protects you. A perfect lock on a door that stands open protects nothing. Most famous failures in cryptography were not a broken cipher. They were a good cipher used in the wrong place, a step left out or a check that was never made. You will spend much of this track learning to read protocols and to ask what each step proves.

### A longer example: an online shop

Follow one purchase and list what must be protected. You open the shop, choose a kettle and pay.

| step | what could go wrong | promise needed |
|---|---|---|
| the page loads | a stranger shows you a fake shop | authentication |
| you type your card number | a listener copies it | confidentiality |
| the order is sent | someone changes the quantity | integrity |
| the shop records it | you later claim you never ordered | non-repudiation |

The first three are handled by the secure connection between your browser and the shop. The fourth usually is not. The shop relies on the card company, on logs and on the law. That is a fair choice, and it shows something useful: not every system needs all four from cryptography. It does need to have decided about each.

Notice also what the list leaves out. A listener can still learn that you visited a kettle shop. The shop itself can read your order, since it is the intended receiver. Confidentiality is always confidentiality **from someone**, so name who.

### Who is inside the circle

Before judging any design, draw a circle around the parties who are allowed to learn the message. Everyone outside is a potential Eve. In the shop, you and the shop are inside. The café wireless, your internet provider and everyone along the route are outside.

Now draw a second circle around the parties who can change the data. It is often larger than you expect. It includes anyone who controls a router on the way, anyone who has broken into one, and software on your own machine. Integrity protects you from all of them at once, because the check is made by the receiver and does not depend on trusting the road.

### Integrity is not the same as a checksum

Files often come with a **checksum**, a short number computed from the data. A checksum catches accidents such as a damaged download. It does not stop Mallory, who changes the file and then computes a new checksum to match. An integrity tool used against attackers needs something Mallory does not have, such as a key, or a trustworthy copy of the fingerprint obtained by another route. The same idea returns in [[HSH-03]].

### Common mistakes

> [!watch] Saying "it is encrypted, so it is secure"
> Encryption gives confidentiality only. Ask separately about integrity, authentication and who holds the keys.

> [!watch] Thinking a password check is the same as encryption
> Proving who you are is authentication. Hiding data is confidentiality. A site may do one and not the other.

> [!watch] Forgetting the active attacker
> A design that only imagines Eve falls to Mallory, who can change, drop and repeat messages.

> [!watch] Calling a shared-key seal a signature
> Anyone who can check it can also make it. It cannot prove anything to a third person.

> [!watch] Believing encryption hides metadata
> Sizes, times and addresses usually stay visible. Plan for that separately.

### Check yourself

<details class="answer">
<summary>Name the four promises in one line each.</summary>

Confidentiality: only the right people read it. Integrity: changes are noticed. Authentication: you know who sent it. Non-repudiation: the sender cannot deny it to a third party.
</details>

<details class="answer">
<summary>A courier can change a letter but cannot read it. Which promise holds and which fails?</summary>

Confidentiality holds. Integrity fails.
</details>

<details class="answer">
<summary>Why does a shared secret key not give non-repudiation?</summary>

Both holders can produce the same seal, so neither can prove to a judge which of them did.
</details>

<details class="answer">
<summary>Is Eve or Mallory the stronger attacker, and why?</summary>

Mallory, because they can do everything Eve does and also alter the traffic.
</details>

<details class="answer">
<summary>With the shift cipher and key 7, what does CAB become?</summary>

C is 2, A is 0 and B is 1. Adding 7 gives 9, 7 and 8, which is JHI.
</details>

<details class="answer">
<summary>Does encrypting a file stop someone deleting it?</summary>

No. Deletion is an availability problem, and encryption does nothing for it.
</details>

### Change one thing

Keep the box picture, but now Alice and Bob have never met. There is no way to give Bob a copy of the key without sending it past the courier. Think about it before the next lessons. It seems impossible, and for most of history it was thought to be. [[CRY-01.03]] shows how it is done.
