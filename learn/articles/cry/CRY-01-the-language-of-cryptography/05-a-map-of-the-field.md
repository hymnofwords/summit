---
id: CRY-01.05
title: "A map of the field"
level: L1
hard: false
prereqs: [CRY-01.03, CRY-01.04]
cues: ["primitive vs protocol", "what is a cryptographic primitive", "standards NIST IETF RFC", "how is a cipher chosen", "AES competition", "theory and practice of cryptography", "cryptographic algorithm lifecycle", "which cryptography should I learn", "don't roll your own crypto"]
---

> [!story] The hardware shop
> A builder does not make screws, hinges and locks. They choose good ones from a shop, and their skill lies in putting them together so that the house stands and the door closes. Some shelves hold simple parts, some hold assemblies, and a label on each says which standard it meets. Cryptography is much the same, and knowing which shelf a thing belongs to saves endless confusion.

You will soon meet names by the dozen: AES, TLS, SHA-256, HMAC, RSA, X.509. They are not the same kind of thing. This lesson draws the map, tells you how an idea becomes a tool that billions use, and explains how this track is laid out.

### Primitives, schemes and protocols

A **primitive** is the smallest useful building block, with one job and a stated security property. A block cipher and a hash function are primitives.

A **scheme** or **construction** combines primitives into something safer or more capable. HMAC is a way of turning a hash function into a message seal. An authenticated encryption mode turns a block cipher into a tool that gives secrecy and integrity together.

A **protocol** is a list of steps between parties that uses primitives and schemes to reach a goal. TLS, which protects web traffic, is a protocol.

| name | kind | job |
|---|---|---|
| AES | primitive (block cipher) | keyed scrambling of 16 bytes |
| SHA-256 | primitive (hash function) | fingerprint of any data |
| HMAC | scheme | seal a message with a shared key |
| AES-GCM | scheme | encrypt and seal together |
| Diffie–Hellman | primitive (key exchange) | agree a secret in public |
| RSA | primitive family | encrypt or sign |
| TLS | protocol | secure a connection |
| X.509 | format standard | describe who owns a key |

### The picture: the builder's yard

> [!picture] Bricks, walls, houses
> | In the picture | In cryptography |
> |---|---|
> | a brick | a **primitive** |
> | a wall section built to a known pattern | a **scheme** |
> | the plan of a whole house | a **protocol** |
> | the building code | a **standard** |
> | a house that collapses with good bricks | a broken **protocol** with sound primitives |
>
> **Where the picture breaks.** A weak brick in a real wall shows cracks and can be noticed. A weak primitive can look perfect for years and fail all at once, when a paper is published. You cannot inspect your way to safety. You rely on the whole community's attention.

![Layers from primitives at the bottom, through schemes, to protocols at the top, with examples in each.](img/layers.svg)

### How an idea becomes a standard

A good tool usually passes through these stages.

1. **A paper.** Somebody proposes a design and argues for its security.
2. **Attack.** Others try to break it. Weak ideas die here, often quickly.
3. **Competition or call.** A standards body invites candidates and lets the public examine them. The American agency NIST ran open competitions that chose AES, the SHA-3 hash and the post-quantum schemes.
4. **Standard.** A precise specification is published, with test values so that implementations agree. NIST publishes FIPS and SP documents. The internet engineering body, the IETF, publishes RFCs.
5. **Deployment.** Libraries implement it and products use it.
6. **Retirement.** Attacks improve or computers grow. The standard is withdrawn, and the old method is allowed only to read old data.

Not all standards are good ones. A standard can be rushed, designed by committee or even deliberately weakened, as a later topic discusses. Widely used and widely studied are better signs than merely being written down.

> [!why] Why an open contest works
> Each team wants every other team's design to fail. So the best people in the world spend years looking for flaws, for free, with the results in public. A closed process gets a few friendly reviewers instead. The difference shows up later, in which algorithms survive.

#### Example: the life of one cipher

The older American standard DES was published in 1977. Its 56-bit key was too short even then, according to critics. By 1998 a purpose-built machine found a DES key in days. A patch, running it three times, kept it alive for two more decades. NIST has since withdrawn that patch too. The full story is [[SYM-02]].

### Theory and practice

Theoretical cryptography asks what is possible at all, and proves things from stated assumptions. Real-world cryptography asks what will actually protect a system tonight. They meet, but they are not the same.

- A proof assumes a clean model. Real computers leak time, power and memory.
- A theoretical scheme may be too slow to use.
- A practical system may have no proof at all, only long survival.

You will meet both. The rule in this track is to learn the idea, build a toy, break a flawed version and then use the library.

#### Example: fingerprinting with a primitive

A hash function is a primitive you can try today. The same input gives the same fingerprint, and one changed letter gives an unrelated one.

```python
import hashlib
for word in (b'summit', b'Summit'):
    print(hashlib.sha256(word).hexdigest()[:16])
```

```output
13984a4e7e0edce8
231a8c82e108725d
```

Only the first letter changed, yet the two fingerprints have nothing visible in common.

### The golden rule

**Do not invent your own cryptography for real data.** This is not modesty. Writing a cipher or protocol that resists every attacker is work that experts fail at, repeatedly, with review. Use standard methods from maintained libraries, the way they are documented. Invent toys to learn, and label them as toys.

The same applies to implementing standards yourself. A correct formula can still leak its key through timing. A tested library has been studied for exactly these faults.

### How this track is laid out

Six groups of topics build on one another.

| group | what you learn |
|---|---|
| Foundations | language, old ciphers, secrecy theory, protocols, mathematics |
| Ciphers | stream and block ciphers, modes, attacks |
| Hashes and randomness | fingerprints, seals, unpredictable numbers |
| Public-key | key exchange, RSA, curves, signatures, the quantum change |
| Keys and systems | certificates, secure connections, messaging, logins, hardware |
| Advanced protocols | proofs that reveal nothing, shared secrets, voting, digital cash |

You do not have to read straight through. The reading routes on the topic pages show shorter paths for users, puzzle solvers and protocol designers.

#### Example: placing a new name

You read that a product "uses ChaCha20-Poly1305". Which shelf? ChaCha20 is a cipher, Poly1305 is a seal, and the pair is a scheme that encrypts and authenticates. So the next question to ask is how it is used: how keys are made, and whether each message gets a fresh number.

### What a standard contains

Open a modern standard and you find the same parts. There is a precise description of inputs and outputs, the steps of the method, the allowed key sizes, warnings about misuse and **test vectors**. A test vector is a known input with its correct output. If your implementation gives the wrong answer for any vector, it is wrong, however reasonable it looks.

```python
import hashlib
print(hashlib.sha256(b'abc').hexdigest())
```

```output
ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad
```

That long value is a published test vector for SHA-256 with the input `abc`. A library that printed anything else would be broken. Every algorithm you build in this track is checked against such values.

### Words for status

Standards bodies use a few words that are worth knowing.

| word | meaning |
|---|---|
| approved or recommended | use it in new designs |
| deprecated | allowed for now, with a warning, and due to go |
| legacy use | only for reading or checking old data |
| disallowed or withdrawn | do not use |

A product can be compliant today and out of date next year, so dates matter. Good documentation says which status a method has and when that was checked. The lessons in this track do the same.

### Where the hard problems lie

The primitives rest on a small number of hard problems. Symmetric methods rest on the difficulty of finding structure in a well-mixed keyed function. Common public-key methods rest on factoring large numbers or on discrete logarithms. The newer post-quantum methods rest on problems about lattices and on hash functions. When a new technique threatens one problem, the whole family built on it moves together. This is why a map of which tool rests on which problem is worth keeping, and why the track returns to it in a later topic.

### A first design review

Put the map to work. A school app stores marks and sends them to parents. A first pass might read: the app uses a secure connection (a protocol), which uses a cipher and a seal (schemes and primitives), with certificates (a format standard) to identify the server. Then ask what remains: who can read the stored database, where its keys are, and how a parent is identified. None of those is answered by the connection. Most real risk sits there.

### How to read about a new tool

When you meet a new name, answer five short questions and write them down.

1. Which shelf is it: primitive, scheme, protocol or format?
2. Which promise does it give?
3. Which hard problem or argument supports it?
4. Who standardised it, and what is its status today?
5. Which maintained library provides it?

If question four has no answer, treat the tool as an experiment. If question five has no answer, think hard before using it, since you would have to write the code yourself and that is where the subtle faults live.

#### Example: working through a name

Take "Argon2id". It is a primitive-level password hashing function. Its job is to make guessing stored passwords slow and costly in memory. It won a public competition, it is described in a published specification, and widely used libraries provide it. The answer to all five questions is short and clear. Now try the same for a product that says it uses "military grade proprietary encryption". No shelf is named, no standard, no library. That is a warning in itself.

### Where surprises come from

History shows that strong tools are often broken through the space around them. A good cipher fed with a predictable key, a good signature with a repeated random number, a good protocol that skipped a certificate check: each of these has caused real losses. The primitives stood firm. This is why the track spends as much time on use and misuse as on design, and why every lesson ends with mistakes to avoid.

### The next steps

With the map in hand, the following topic takes you back to pen and paper. Classical ciphers are weak, but their breaking teaches the methods that modern analysts still use: counting, guessing a period and using known text. Meeting those ideas on small examples makes the later, heavier attacks feel familiar.

Keep that map by you. It will be updated as each topic fills in a shelf, and it is the quickest way to notice when a claim does not fit.

### Common mistakes

> [!watch] Thinking a good primitive makes a good system
> Most failures are in how parts are joined and used.

> [!watch] Treating "standard" as "safe for ever"
> Standards are retired. Check the current status before choosing.

> [!watch] Choosing a method because it is secret or new
> Choose what has been studied widely and long.

> [!watch] Copying a formula from a paper into production
> Use a maintained library that handles padding, randomness and timing.

> [!watch] Mixing up hashing, encryption and signing
> A hash has no key and cannot be undone. Encryption can be reversed with a key. A signature proves origin.

### Check yourself

<details class="answer">
<summary>Is TLS a primitive, a scheme or a protocol?</summary>

A protocol.
</details>

<details class="answer">
<summary>What does a standards body add to a good idea?</summary>

A precise specification with test values, so that independent implementations agree.
</details>

<details class="answer">
<summary>Why can a system with excellent primitives still be broken?</summary>

The protocol may miss a check, reuse a value or trust the wrong key.
</details>

<details class="answer">
<summary>What should you do before using a method you read about?</summary>

Find its current standing: whether it is recommended, and whether a maintained library provides it.
</details>

<details class="answer">
<summary>Is HMAC a primitive?</summary>

It is a scheme that builds a message seal from a hash function.
</details>

<details class="answer">
<summary>Name one reason a theoretical proof may not protect a real program.</summary>

The model may ignore leaks such as timing, or the code may not match the scheme that was proved.
</details>

### Change one thing

Suppose a new attack halves the security of one primitive you rely on, say from 128 bits to 64. Which products would you have to find, and could you swap the primitive without redesigning them? Systems built to allow that swap are said to have **crypto agility**, and you will need it for the change to post-quantum methods.
