---
id: CRY-01.03
title: "Two keys: the surprising half"
level: L1
hard: false
prereqs: [CRY-01.02]
cues: ["public key cryptography", "asymmetric encryption", "key exchange", "digital signature", "public key and private key", "how can strangers share a secret", "Diffie Hellman idea", "man in the middle", "RSA idea", "difference between signing and encrypting"]
---

> [!story] The open padlock
> You want strangers to be able to send you locked boxes. You cannot meet them all to hand out keys. So you have thousands of identical open padlocks made, and you leave them in a basket outside your door. Anyone may take one, put a letter in a box and snap the padlock shut. Only your key, which never left your pocket, opens it. Even the person who shut it cannot open it again.

For most of history, people assumed that to share secrets you first had to share a secret. In the 1970s that turned out to be false. This lesson introduces the three tools that came out of the discovery, without the mathematics yet. The mathematics arrives in the public-key topics.

### Two keys instead of one

In **asymmetric**, or **public-key**, cryptography each person has a pair of keys that belong together.

- The **public key** may be given to anyone, printed in a directory or sent openly.
- The **private key** stays with its owner.

The two are linked by mathematics, but the private key cannot practically be worked out from the public one. "Practically" means that the best known method would take far longer than anyone can wait.

Public-key methods come in three main tools. They look similar and do different jobs.

| tool | what it gives you | who uses which key |
|---|---|---|
| **key exchange** | a new shared secret | each side uses its own private key and the other's public key |
| **public-key encryption** | a message only one person can read | encrypt with the receiver's public key, decrypt with their private key |
| **digital signature** | proof of who wrote something | sign with the writer's private key, check with their public key |

### The picture: paint, padlock and seal

> [!picture] Three everyday objects
> | In the picture | In cryptography |
> |---|---|
> | mixing two paints: easy to do, hard to undo | a **one-way** operation |
> | a shared mixture that both can make | a **shared secret** from a key exchange |
> | the open padlock in the basket | a **public key** |
> | the key in your pocket | the **private key** |
> | a signet ring pressed into wax | a **signature** |
> | everyone who knows the ring's mark | anyone holding the **public key** |
>
> **Where the picture breaks.** A wax seal is the same on every letter, so it could be cut off one and stuck on another. A digital signature is computed from the message itself. Move it to another message and it no longer checks. It is far stronger than ink or wax, in one way. It is also weaker in another: if your private key is copied, the forger's signatures are exactly as good as yours.

![Three tools side by side: key exchange makes a shared secret, public-key encryption sends a secret one way, and a signature proves who wrote a message.](img/three.svg)

### Tool one: agreeing on a secret in public

Alice and Bob shout numbers across a crowded room, and at the end they both know a secret that the room does not. That is a **key exchange**. The first published method is **Diffie–Hellman**, from 1976.

The idea with paint: they agree openly on a yellow paint. Alice secretly picks red, mixes it with yellow and sends the orange result. Bob secretly picks blue and sends green. Alice adds her secret red to Bob's green. Bob adds his secret blue to Alice's orange. Both now hold yellow plus red plus blue. A watcher has yellow, orange and green, and cannot unmix any of them.

With numbers it looks like this. Everyone knows a prime, 23, and a base, 5.

```python
p, g = 23, 5
a, b = 6, 15                  # Alice's and Bob's secrets
A = pow(g, a, p)              # sent openly by Alice
B = pow(g, b, p)              # sent openly by Bob
print(A, B)
print(pow(B, a, p), pow(A, b, p))
```

```output
8 19
2 2
```

Both reach 2 without ever sending $a$ or $b$. Here `pow(g, a, p)` means $g^a$ divided by $p$, keeping the remainder. With numbers this small, an attacker could try every secret in a blink. With numbers hundreds of digits long, no one knows how. How and why is [[PUB-01]].

This is a toy for learning, not protection for data.

### Tool two: a message for one reader

To send Bob a secret, Alice looks up Bob's public key, encrypts with it and sends the result. Only Bob's private key opens it. Alice herself cannot read it back.

Public-key operations are slow compared with symmetric ones. So real systems do not encrypt whole files this way. They make a fresh random symmetric key, encrypt the file with that, and encrypt only the little key with the receiver's public key. This is a **hybrid** system, and it is how most encrypted messages travel. You will meet it again in [[PUB-04]].

### Tool three: proof of who wrote it

To sign, Alice runs her **private** key over the message and attaches the result, the **signature**. Anyone with her public key can check it. A check that succeeds says two things at once.

- The signer held Alice's private key.
- The message has not changed since it was signed.

Because only Alice holds that key, a judge can be shown the signature and the public key. This gives the non-repudiation that a shared key cannot give, as [[CRY-01.01]] explained.

Do not describe signing as "encrypting with the private key". One famous method does work that way in a bare form, but most signature methods have no encryption step at all, and the bare form is unsafe.

#### Example: which tool for which job

| job | tool |
|---|---|
| Your browser and a website need a fresh key | key exchange |
| A stranger sends you a confidential file | public-key encryption |
| A software maker lets you verify an update | digital signature |
| You log in to a server with no password | digital signature over a challenge |

The fourth row is worth a pause. The server sends a random number. You sign it. The server checks the signature with your stored public key. Nothing secret crosses the wire, and yesterday's answer is useless today because the number is new.

### The catch: whose public key is it

Public keys solve the delivery of secrets. They do not solve **trust**. Suppose Mallory stands between Alice and Bob. Alice asks for Bob's public key, and Mallory hands over their own. Alice encrypts to it. Mallory decrypts, reads, re-encrypts to Bob's real key and sends it on. Neither notices. This is the **man-in-the-middle** attack.

The same happens to a plain key exchange: Mallory runs one exchange with Alice and another with Bob.

> [!why] Why the mathematics cannot save you here
> Every step Mallory performed was a correct use of the method. The mathematics proves that only the holder of a private key can do certain things. It says nothing about who that holder is. The missing link between a key and a name has to come from somewhere else: meeting in person, a trusted third party that signs statements about keys, or remembering a key from the first contact.

Those three answers are the backbone of a later topic.

#### Example: a signature cannot be moved

A toy signature with tiny numbers shows why copying it to another message fails. The public key is $(n, e) = (3233, 17)$ and the private key is $d = 2753$. The "message" is a number below $n$.

```python
n, e, d = 3233, 17, 2753
message = 65
signature = pow(message, d, n)
print(pow(signature, e, n) == message)
print(pow(signature, e, n) == 66)
```

```output
True
False
```

The signature checks out against the message it was made from and not against another. Real signatures first fingerprint the message with a hash and add careful padding, as [[PUB-05]] explains. This bare version is unsafe.

### Symmetric and asymmetric together

The two families are partners. A typical secure connection uses all three tools and then a symmetric cipher:

1. A key exchange creates fresh secret material.
2. A signature from the server shows who it exchanged with.
3. A symmetric cipher protects the data that follows.

Each does the part it is good at. The asymmetric tools solve the meeting problem. The symmetric ones do the heavy lifting.

### Trapdoors, in words

What makes a key pair possible is a **one-way function with a trapdoor**. A one-way function is easy to compute and hard to reverse. Breaking a plate is the everyday picture, since putting the pieces back is far harder than dropping it. A trapdoor is a secret that makes reversing easy for its holder. The public key lets anyone go forwards. The private key is the trapdoor that lets its owner come back.

Nobody has proved that such functions exist. What we have are candidates that have resisted attack for decades. One is multiplying two large primes, where recovering the factors from the product is the hard direction. Another is raising a number to a secret power in a suitable arithmetic, where recovering the power is the hard direction.

```python
p, q = 1009, 1013
n = p * q
print(n)
factor = next(d for d in range(2, n) if n % d == 0)
print(factor, n // factor)
```

```output
1022117
1009 1013
```

With primes this small, a loop recovers them instantly. The multiplication took one step. The search took about a thousand. With primes of 300 digits each, the multiplication still takes a blink, while no known method finds the factors in any useful time.

### What each tool does not do

It helps to state the limits plainly.

- A **key exchange** does not say who you exchanged with.
- **Public-key encryption** does not say who sent the message, since anyone may use your public key.
- A **signature** does not hide the message.

So each is incomplete on its own, and protocols combine them. When you read that a message was "encrypted with your public key", ask who could have sent it. The answer is anyone.

### Numbers of keys again

Public keys also fix the key-counting problem from [[CRY-01.02]]. With $n$ people, symmetric methods needed about $n^2/2$ secret keys. With key pairs, each person makes one pair. That is $n$ public keys to publish and $n$ private keys to protect. For ten thousand people, that is ten thousand pairs instead of nearly fifty million shared keys.

The price is that every public key must be trustworthy. The secrecy problem has been exchanged for an authenticity problem, which is usually easier, but it is not free.

### A story about order

People sometimes combine a signature and encryption, and the order matters. Signing first and then encrypting keeps the signature private. Encrypting first and then signing lets anyone replace your signature with their own on the same ciphertext. There are further traps with either order, and [[CRY-05.06]] takes them apart. For now, remember that joining two good tools is a design step, not an afterthought.

#### Example: what an observer records

Watch an exchange in your own café scene. Alice sends a public value, Bob sends one, then encrypted data flows. The observer can store all of it. If the private values used for the exchange are thrown away afterwards, then stealing a server's long-term key next year does not unlock the stored traffic. This property is called **forward secrecy**, and modern connections aim for it.

### Common mistakes

> [!watch] Encrypting with your own public key when you mean the other person's
> Encrypt to the receiver. Sign with yourself.

> [!watch] Assuming a public key belongs to the name next to it
> Anyone can create a key pair and label it. Check how the label was established.

> [!watch] Using a key exchange with no authentication
> It stops Eve and not Mallory.

> [!watch] Treating a signature as secrecy
> A signature proves origin. The message stays readable unless it is also encrypted.

> [!watch] Sharing a private key to make life easier
> Once two parties hold it, signatures can no longer say which of them signed.

### Check yourself

<details class="answer">
<summary>Alice wants only Bob to read a note. Whose key does she encrypt with?</summary>

Bob's public key.
</details>

<details class="answer">
<summary>Alice wants everyone to know a notice is hers. Which key does she use?</summary>

She signs with her private key.
</details>

<details class="answer">
<summary>Why do systems mix public-key and symmetric methods?</summary>

Public-key operations are slow, so they protect a short key and the symmetric cipher protects the bulk of the data.
</details>

<details class="answer">
<summary>What does a key exchange give you?</summary>

A secret that both sides know and a watcher does not.
</details>

<details class="answer">
<summary>Why does man-in-the-middle not contradict the mathematics?</summary>

The mathematics is followed correctly. The failure is believing that a key belongs to the person you think.
</details>

<details class="answer">
<summary>In the number example, what would a watcher have to find to get the secret?</summary>

One of the private exponents, from the public values. For large numbers no practical way is known.
</details>

### Change one thing

In the basket-of-padlocks story, suppose Mallory quietly swaps your basket for one full of their own padlocks. Everything else is as before. Who reads the letters, and how long before you notice? That single swap is the whole problem of public-key trust.
