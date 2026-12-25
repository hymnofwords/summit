---
id: CRY-01.02
title: "Keys, and why the method is public"
level: L0
hard: false
prereqs: [CRY-01.01]
cues: ["what is a key", "keyspace", "Kerckhoffs principle", "security through obscurity", "should I keep my algorithm secret", "why publish a cipher", "brute force all keys", "symmetric encryption", "stream cipher and block cipher"]
---

> [!story] The lock everyone can buy
> A good lock is sold in shops. A burglar can buy one, take it apart and study every pin at leisure. It still keeps the burglar out of your house, because owning a copy of the lock does not give them your key. Now imagine a "secret lock" whose safety depends on nobody knowing how it works. The first one stolen ends the secret for every house that uses it.

In [[CRY-01.01]] you met a key without asking what it is. This lesson does, and it shows why modern cryptography deliberately publishes its methods.

### What a key is

A **key** is a value that controls how a method behaves. The same method with a different key produces different ciphertext from the same message. Holders of the right key can reverse it. Others cannot.

The set of all possible keys is the **keyspace**. For the shift cipher it has 26 members. For a lock with four dials of ten digits it has ten thousand. For a modern cipher with a 128-bit key it has $2^{128}$, which is about $3.4 \times 10^{38}$.

A **bit** is one yes-or-no choice. A key of $n$ bits gives $2^n$ keys, so each extra bit doubles the keyspace. Ten extra bits multiply it by about a thousand.

A **cryptosystem** is the whole package: the method, the possible messages, the possible ciphertexts and the possible keys.

### The picture: the combination lock

> [!picture] The same model of lock on every door
> | In the picture | In cryptography |
> |---|---|
> | the lock's design | the **algorithm** |
> | the numbers you set | the **key** |
> | how many settings exist | the **keyspace** |
> | trying every setting | **brute force** |
> | the lock catalogue anyone can read | the **published standard** |
>
> **Where the picture breaks.** A thief must try dials one at a time, by hand, at your door. A computer can try keys by the billion, at home, on a copy of the ciphertext, with nobody watching. So a keyspace that is enormous for a hand is tiny for a machine. A cipher also has to resist cleverness far beyond trying settings.

### Secret method against secret key

Early cryptography often relied on the method being unknown. Such a method is called a **restricted algorithm**. It has four problems that no amount of care removes.

1. **One leaver spoils it.** If somebody quits the group or a device is stolen, everyone must change the method, not merely a setting.
2. **No review.** Only the few people inside can look for flaws, and they are rarely experts in breaking ciphers.
3. **No standard products.** Nobody can sell you a tested chip or library for a method nobody may see.
4. **Secrets in software leak.** A program that runs on a customer's computer can be taken apart. The method is then public anyway, and you did not prepare for that.

With a key, all four go away. A lost key is replaced by a new key. The method stays, and the whole world can examine it.

### Kerckhoffs's principle

In 1883 a Dutch scholar, Auguste Kerckhoffs, set out rules for military ciphers. The one still quoted is this: **assume the enemy knows the method, and put all the secrecy in the key.**

It is sometimes misread as "publish everything". It says something narrower and stronger. Your security must survive the method becoming known. You may still choose not to shout about what you use, but you must not depend on silence.

> [!why] Why openness makes a cipher stronger
> A cipher cannot be proved safe in most cases. Confidence comes from many skilled people trying hard to break it for many years and failing. A secret cipher receives none of that attention. Its designer's failure to break it shows only the limit of the designer. Anybody can invent a cipher that they cannot break themselves.

The American cipher AES is the standard example. It was chosen by an open competition run by the standards agency NIST. Teams sent in designs, everyone was invited to attack them, and after several years one was selected. You will study it in [[SYM-03]].

### Same key at both ends

When the key that encrypts is the same as the key that decrypts, or each can be worked out from the other, the scheme is **symmetric**. It is also called secret-key encryption.

Symmetric ciphers come in two shapes.

- A **stream cipher** works on the message bit by bit or byte by byte as it arrives.
- A **block cipher** works on fixed-size groups, for example 16 bytes at a time.

Both are fast, and both share one difficulty. Alice and Bob must already hold the same key, and they must have got it there safely. For two people who can meet, that is easy. For your browser and a website it has visited once, it is not, and [[CRY-01.03]] shows the way out.

#### Example: the cost of one key per pair

With symmetric keys every pair of people needs its own key, or else one friend can read what you send another. For $n$ people the number of pairs is $\frac{n(n-1)}{2}$.

| people | keys needed |
|---:|---:|
| 2 | 1 |
| 10 | 45 |
| 100 | 4 950 |
| 10 000 | 49 995 000 |

Every one of those keys must be delivered secretly, stored safely and replaced when lost. That growth is the key distribution problem.

### Breaking a secret method

A restricted method looks safe to the person who wrote it. Here is one: each letter is moved forward by its position in the message, counting from zero. No key is involved.

```python
def secret_method(text):
    return ''.join(chr((ord(c) - 65 + i) % 26 + 65) for i, c in enumerate(text))

print(secret_method('AAAAAAAAAA'))
print(secret_method('ATTACKATDAWN'))
```

```output
ABCDEFGHIJ
AUVDGPGALJGY
```

Look at the first line. Somebody who can get the program to encrypt their own text learns the whole method at once, from one message of repeated letters. After that, every past and future message is readable, and there is no key to change.

The second line shows something else: a repeated letter in the message does not stay repeated, so it looks scrambled. Looking scrambled is not evidence of strength.

#### Example: the same idea with a key

Now let the shift for position $i$ come from a short key word, repeating. The method is public, and the key is the secret.

```python
def keyed(text, key, sign=1):
    return ''.join(chr((ord(c) - 65 + sign * (ord(key[i % len(key)]) - 65)) % 26 + 65)
                   for i, c in enumerate(text))

c = keyed('ATTACKATDAWN', 'LEMON')
print(c)
print(keyed(c, 'LEMON', -1))
print(keyed(c, 'MELON', -1))
```

```output
LXFOPVEFRNHR
ATTACKATDAWN
ZTUACJAUDAVN
```

Knowing how the method works is not enough. The wrong key gives rubbish. This is the Vigenère cipher, and it is still weak for a different reason: the key repeats, which [[CRY-02.03]] exploits. Kerckhoffs's principle is necessary for good design. It is not sufficient.

This code is a toy for learning, not protection for data.

#### Example: counting keys against a machine

Suppose a machine tries a thousand million keys each second.

| key length in bits | time to try them all |
|---:|---|
| 20 | about a thousandth of a second |
| 40 | about 18 minutes |
| 56 | about 2.3 years |
| 64 | about 585 years |
| 128 | about $10^{22}$ years |

Many machines working together divide these times, which is why 56 bits, once a standard, is now far too short. Sizes are the subject of [[CRY-04]].

### What a key is not

- A key is **not a password**. People choose passwords from a small, predictable set. A key must be chosen at random from the whole keyspace.
- A long key does **not** make a bad method good. A simple substitution cipher has more than $10^{26}$ keys and falls to letter counting in minutes, as [[CRY-02.02]] shows.
- A key is **not permanent**. Keys are made, used, replaced and destroyed. That life is the subject of a later topic.

### Where keys come from

A key should be chosen **uniformly at random**: every key in the keyspace equally likely. Operating systems offer a generator built for this purpose, and in Python it is the `secrets` module.

```python
import secrets
key = secrets.token_bytes(16)
print(len(key), len(key) * 8)
```

```output
16 128
```

The bytes themselves differ every run, so only their count is printed. Never make a key from the clock, the process number or an ordinary random function meant for games. Each of these has few possible starting states, and an attacker tries them all. This fault has broken real products, and [[HSH-04]] returns to it.

#### Example: a keyspace that is smaller than it looks

A device makes a 128-bit key from a generator seeded with the time in seconds at which it was switched on. The attacker knows the week it was made. A week has 604 800 seconds. The key has 128 bits on paper and fewer than 20 bits in fact, since $2^{20}$ is about a million. A laptop finds it in moments. The length of a key and the **unpredictability** of a key are different numbers, and only the second protects you.

### Life and death of a key

A key has a life: it is made, delivered, used, stored, replaced and destroyed. Trouble can strike at each stage. It can be guessed at birth, copied in delivery, printed into a log while in use, stolen from storage or forgotten after use so that an old copy lies on a disk. Good practice gives each key one purpose, limits how long it is used and replaces it at once if there is doubt.

One purpose per key is worth a sentence. A key that both encrypts and seals, or both signs and decrypts, can let an answer in one role serve as a weapon in the other. Making separate keys costs almost nothing.

### When secrecy of the method still helps

Keeping your choice of method quiet does no harm and may slow a casual attacker. That is a bonus, and you must never count on it. The test is simple. Imagine that tomorrow your whole design is published in a newspaper. If you would only have to shrug, it is well built. If you would have to shut the system down, it is not.

#### Example: two users, one method

Alice and Carol use the same published cipher with different keys. A message Alice sends to Bob cannot be read by Carol, although Carol knows the method as well as anyone. The method is shared by millions, and the keys keep the conversations apart. That is the arrangement behind every secure website you visit.

### Common mistakes

> [!watch] Hiding the method and calling it security
> Secrecy of the method is lost the first time a copy is stolen or examined. Put the secrecy in a key.

> [!watch] Trusting your own inability to break it
> That tests you, not the cipher. Only public attack by experts gives confidence.

> [!watch] Judging strength by keyspace alone
> A large keyspace stops trying every key. It does not stop a shortcut.

> [!watch] Using a word or date as a key
> It shrinks the real keyspace to the guesses an attacker tries first.

> [!watch] Writing your own cipher for real data
> Use a standard method from a maintained library. Experiments are for learning.

### Check yourself

<details class="answer">
<summary>What does Kerckhoffs's principle ask you to assume?</summary>

That the attacker knows the whole method, so only the key protects you.
</details>

<details class="answer">
<summary>How many keys does a 10-bit key give?</summary>

$2^{10} = 1024$.
</details>

<details class="answer">
<summary>Why does adding one bit matter so much?</summary>

It doubles the number of keys, so it doubles the work of trying them all.
</details>

<details class="answer">
<summary>Twenty people each need a private line to every other. How many keys?</summary>

$20 \times 19 / 2 = 190$.
</details>

<details class="answer">
<summary>Is a secret method with no key ever acceptable for real data?</summary>

No. It cannot be reviewed or replaced, and one leak exposes everything.
</details>

<details class="answer">
<summary>What is the difference between a stream cipher and a block cipher?</summary>

A stream cipher handles bits or bytes one at a time. A block cipher handles fixed-size groups.
</details>

### Change one thing

In the keyed example, make the key as long as the message, chosen at random and never used again. The method has not changed at all. Yet the result can no longer be broken by any amount of computing. You will prove this in [[CRY-03.01]], and you will also see why it is rarely practical.
