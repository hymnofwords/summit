---
id: CRY-01.04
title: "What an attacker is allowed to do"
level: L1
hard: false
prereqs: [CRY-01.02]
cues: ["attack models", "ciphertext only attack", "known plaintext attack", "chosen plaintext attack", "chosen ciphertext attack", "total break", "computationally secure", "unconditionally secure", "work factor", "brute force", "rubber hose"]
---

> [!story] Testing a safe
> A safe maker does not ask "can a burglar open it?" Every safe opens eventually. The maker asks harder questions. Which tools may the burglar bring? How long are they left alone with it? Do they have the drawings? Has the burglar seen it being opened? Each answer changes the rating. A safe is rated against a stated attacker, and so is a cipher.

A claim that something is "secure" is empty until it says against whom, and what that attacker is able to do. This lesson gives you the standard list of powers and the standard list of ways a cipher can lose.

### What the attacker starts with

By Kerckhoffs's principle ([[CRY-01.02]]) the attacker knows the method. They want the plaintext or the key. What they are given differs.

**Ciphertext only.** The attacker sees some ciphertexts and nothing else. This is the weakest attacker. A cipher that falls to it is hopeless.

**Known plaintext.** The attacker has some messages and their encryptions. This is common. Letters begin with greetings, files begin with fixed headers, and a protocol's first bytes are predictable.

**Chosen plaintext.** The attacker may pick messages and see them encrypted. It sounds far-fetched until you notice that any server that encrypts something you supplied is doing it for you.

**Adaptive chosen plaintext.** The attacker chooses the next message after studying the earlier answers. A conversation is much stronger than a single list.

**Chosen ciphertext.** The attacker may submit ciphertexts and learn something about the decryption. Even a server that answers only "that was badly formed" leaks enough to matter, as [[SYM-04.04]] shows.

**Chosen key.** The attacker knows or controls relations between keys, for example that one key is another plus one. It is strange and rarely practical, but designs are checked against it.

**Coercion and theft.** Somebody is bribed or threatened, or a laptop is stolen. The jargon is rubber-hose cryptanalysis. No mathematics stops it, and it is often the cheapest route.

### The picture: the locked-room contest

> [!picture] How much help does the contestant get
> | In the picture | In cryptography |
> |---|---|
> | you may only look at the locked box | **ciphertext only** |
> | you saw what went into some boxes | **known plaintext** |
> | you may ask for things to be locked away | **chosen plaintext** |
> | you may ask for boxes to be opened | **chosen ciphertext** |
> | you change your request after each result | **adaptive** |
> | you threaten the owner | **coercion** |
>
> **Where the picture breaks.** A contest has one box and one winner. A cipher protects millions of messages under one key, and an attacker may be content with one of them, or with a single bit of information about any of them.

![A ladder of attacker powers, from seeing only ciphertext at the bottom to choosing ciphertexts and adapting at the top.](img/ladder.svg)

### Known plaintext in action

A shift cipher falls to a single known letter. If you know that a message began with H and the ciphertext began with K, the key is 3.

```python
def shift(text, key):
    return ''.join(chr((ord(c) - 65 + key) % 26 + 65) for c in text)

known_plain, known_cipher = 'H', 'K'
key = (ord(known_cipher) - ord(known_plain)) % 26
print(key)
print(shift('KHOOR', -key))
```

```output
3
HELLO
```

With a weak method, one known pair gives away everything. A good modern cipher must leak nothing useful even when the attacker has millions of pairs of their own choosing.

#### Example: what a chosen message reveals

Suppose a server encrypts, with a fixed secret shift, any text you send. You send the single letter A, which is zero. The answer is the key letter itself. One request, one answer, key recovered.

This is why a strong cipher must survive chosen plaintext. Attackers can often arrange to have their own text encrypted, for example by sending you an email that your system will store encrypted.

### How badly is it broken

Not every success is equal. In decreasing order of damage:

| kind of break | what the attacker gets |
|---|---|
| **total break** | the key |
| **global deduction** | a way to decrypt without the key |
| **instance deduction** | the plaintext of one particular ciphertext |
| **information deduction** | some fact about the key or message, such as a few bits |

A published attack that finds a few bits of information is still a warning. Attacks only get better, never worse.

### Two meanings of secure

**Unconditionally secure** means that even with unlimited computing the attacker cannot learn the message, because the ciphertext does not contain enough information. The one-time pad is such a method, and [[CRY-03]] proves it.

**Computationally secure** means that breaking it is possible in principle, but needs more time, memory or data than any attacker has. Nearly everything in daily use is of this kind.

Trying every key in turn is called **brute force**. It works against every computationally secure cipher. So the best such a cipher can offer is that no method is much faster than brute force, and that brute force is out of reach.

> [!why] Why "no one has broken it" is the usual guarantee
> For most ciphers there is no proof that a fast attack cannot exist. What there is: years of intense public study without success. Some public-key schemes come with a reduction, meaning a proof that breaking the scheme would solve a famous hard problem. Even then, nobody has proved that problem hard.

### Measuring an attack

Three costs describe an attack.

- **Data**: how many messages or pairs it needs.
- **Time**: how much computing, often called the **work factor**.
- **Memory**: how much it must store.

An attack needing $2^{43}$ known plaintexts is important to cryptographers even though no real system may ever hand over that much data. An attack needing $2^{40}$ time and a handful of messages breaks a real product tonight.

#### Example: comparing two attacks

| attack | data | time | memory |
|---|---|---|---|
| X | 2 pairs | $2^{80}$ | tiny |
| Y | $2^{43}$ pairs | $2^{43}$ | $2^{20}$ |

Which is better for the attacker? Y does far less computing, but it needs about nine million million pairs under the same key. If the key is changed after $2^{20}$ messages, Y never gets its data and X is the only threat. Key lifetime is therefore a defence.

#### Example: the cost of a brute force

A machine tests a million keys per second. A 40-bit key space has about $1.1 \times 10^{12}$ keys. That is about 1.1 million seconds, or about 13 days. On average the search succeeds after half the keys, so about 6 or 7 days.

### Reading an attack announcement

When you read that a cipher has been "broken", ask five things. Which version, and how many rounds? What powers does the attacker need? How much data, time and memory? Which kind of break? Does it apply to the way you use the cipher? A "break" of a reduced version of a cipher is a research step, not a reason to panic. A practical break of the full cipher is a reason to move.

### A story from war

In the Second World War, codebreakers gained known plaintext by guessing what messages would say. Weather reports followed fixed patterns, and officials opened and closed letters in the same way. Sometimes the breakers caused a message to be sent: they did something they knew would be reported, then watched for the report. That is chosen plaintext, carried out with real ships and real mines. Such history explains why modern designers treat these powers as normal.

A software file is a good modern example. Source code is full of words such as `return` and `else`. A compiled program begins with a fixed header. Anyone who holds an encrypted program already knows a good deal of its plaintext.

### Indistinguishability

Modern definitions of secure encryption ask for more than "the attacker cannot recover the message". Imagine a game. The attacker picks two messages. One of them is encrypted, chosen by a coin toss. The attacker must say which. A scheme is good if the attacker does no better than guessing, even after many chosen encryptions.

This catches leaks that older definitions miss. If a method always encrypts the same message the same way, the attacker encrypts both candidates and compares. So it loses at once.

```python
def shift(text, key):
    return ''.join(chr((ord(c) - 65 + key) % 26 + 65) for c in text)

secret_key = 11
m0, m1 = 'YES', 'NOO'
challenge = shift(m1, secret_key)
guess = m0 if shift(m0, secret_key) == challenge else m1
print(challenge, guess)
```

```output
YZZ NOO
```

The attacker in this toy asked the system to encrypt one of the candidates and compared. Any method without fresh randomness in each encryption fails the same way. This is why modern encryption uses a new random or numbered value every time, a theme that returns in [[SYM-04]].

### Attacks that need no break

Some of the worst losses come from a stolen key, a lost laptop without protection or an employee who is tricked into approving a request. None of these needs a single line of cryptanalysis. When you model an attacker, list these too, and decide what limits the damage: short key lives, separate keys, the ability to revoke, and records that show when something was used.

### Matching the model to the system

The right model depends on how your system behaves, so ask what an attacker can make it do.

| system | a fair model |
|---|---|
| a backup file sent to cold storage | ciphertext only, perhaps some known headers |
| a mail server that encrypts whatever arrives | chosen plaintext |
| a web service that rejects malformed messages with different errors | chosen ciphertext |
| a chat app with many users | adaptive chosen plaintext and ciphertext |

When in doubt, design against the strongest reasonable attacker. The cost of a stronger scheme is small today, while the cost of being wrong about your attacker is total.

#### Example: the replay

Mallory records a message that says "pay ten pounds to Carol" and sends it again. No key was broken and no plaintext was read. The receiver accepts a genuine, correctly sealed message twice. This is a **replay** attack. A cipher or a seal alone cannot stop it. The protocol must include a number used once, a counter or a time, and the receiver must check it.

Replay shows why attack lists for ciphers are not the whole story. A protocol has its own set of attacks, and they begin where the primitives end, which [[CRY-05.01]] takes up.

### Security margins

Designers leave room for attacks to improve. A cipher may have fourteen rounds where the best known attack reaches seven. The gap is the **security margin**. A new paper that reaches eight rounds does not break the cipher, but it shrinks the margin, and people watch. If margins shrink for years, standards begin to plan a successor long before anything fails in practice.

#### Example: writing the model down

One honest sentence is often enough. "The attacker reads and changes all traffic, can ask our server to encrypt text they choose, but cannot read our server's memory." Every later design choice can then be tested against it. If a choice fails against that sentence, change the choice. If the sentence is wrong, change the sentence first.

### Common mistakes

> [!watch] Designing only for an attacker who listens
> Many real attackers can send messages and watch the replies.

> [!watch] Thinking brute force is the only attack
> A shortcut can exist even when the keyspace is huge.

> [!watch] Calling a tiny leak harmless
> One bit per question becomes a whole message after enough questions.

> [!watch] Reading a reduced-round attack as a full break
> Check which version of the cipher was attacked.

> [!watch] Ignoring people
> Theft, bribery and threats bypass the mathematics entirely.

### Check yourself

<details class="answer">
<summary>You have a stolen ciphertext file and its method, and nothing else. Which attack is this?</summary>

Ciphertext only.
</details>

<details class="answer">
<summary>A web form's text is stored encrypted and you can read the stored form. Which power do you have?</summary>

Chosen plaintext.
</details>

<details class="answer">
<summary>Which is worse, total break or instance deduction?</summary>

Total break, because it gives the key and so every message.
</details>

<details class="answer">
<summary>What is the work factor?</summary>

The amount of computing an attack needs.
</details>

<details class="answer">
<summary>Why can a one-time pad not be brute forced?</summary>

Trying all keys produces every possible message of that length, and nothing says which was meant.
</details>

<details class="answer">
<summary>Why does changing keys often help?</summary>

It limits how much data an attack can collect under any one key.
</details>

### Change one thing

Give the attacker one more power: they can see how long your decryption takes. None of the models above mentioned time, yet real attackers have used it to steal keys. Side channels like this are the subject of [[KEY-07]], and a reminder that the model you write down is never the whole world.
