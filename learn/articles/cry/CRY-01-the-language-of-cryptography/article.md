## The 60-second version

Cryptography protects messages and proves claims using mathematics. It does four separate jobs: **confidentiality** (only the right people read), **integrity** (changes are noticed), **authentication** (you know who sent it) and **non-repudiation** (the sender cannot deny it to a third person) ([[CRY-01.01]]). One tool rarely does all four.

A method is made public and the secrecy lives in a **key**. This is Kerckhoffs's principle ([[CRY-01.02]]). If the method must stay secret, it cannot be reviewed or replaced, and it usually fails.

There are two families. **Symmetric** methods use one shared key and are fast. **Public-key** methods use a matched pair: a public key anyone may hold and a private key that stays with its owner. They give three tools: key exchange, encryption to a stranger and digital signatures ([[CRY-01.03]]).

Security is always security against someone. The standard list of attacker powers runs from seeing only ciphertext to choosing both plaintext and ciphertext ([[CRY-01.04]]).

Finally, the parts have shelves. **Primitives** are building blocks, **schemes** combine them and **protocols** are steps between parties. Do not invent your own for real data ([[CRY-01.05]]).

## Use this when

**You are reading about any security product.** Ask which of the four promises it makes, and what provides each one ([[CRY-01.01]]).

**Someone says their method is secret and therefore safe.** It is not. Ask what happens when the method leaks ([[CRY-01.02]]).

**You need two strangers to talk privately.** You need a public-key tool and a way to trust the public key ([[CRY-01.03]]).

**You hear that a cipher was broken.** Ask which powers the attacker needed, how much data and time, and which version ([[CRY-01.04]]).

**You meet an unfamiliar name.** Place it first: primitive, scheme, protocol or standard ([[CRY-01.05]]).

**You are choosing what to learn next.** Old ciphers in [[CRY-02]] show how attacks work. The theory of unbreakable secrecy is in [[CRY-03]]. Key sizes are in [[CRY-04]]. Protocols are in [[CRY-05]].

**Not this topic:** how threats are modelled for a whole system is in [[SEC-01]]. How data travels across networks is in [[NET-01]]. This topic gives the vocabulary that later topics assume.

### Three promises about a letter

Imagine receiving a sealed letter with a signature. You might ask who could read it, whether the words changed in transit and who wrote it. Would one answer settle all three?

A sealed envelope illustrates confidentiality. A seal that reveals changes illustrates integrity. Checking the signature against a trusted example illustrates authentication. Real systems often combine these services. Naming the promise first makes it easier to see why someone might sign a public announcement even though everyone is welcome to read it.

## When you're stuck on a problem like this

Use these questions on any design, from a school project to a bank transfer.

1. **Who is talking?** Name each party. Name who must not learn anything, and who must not be able to change anything.
2. **Which promises are needed?** Write yes or no beside confidentiality, integrity, authentication and non-repudiation ([[CRY-01.01]]).
3. **What does the attacker get?** Only the traffic, or the chance to send messages of their own? Assume they know the method ([[CRY-01.04]]).
4. **Where are the keys?** Who makes each one, who holds it, how does the other party get it and what happens if it leaks ([[CRY-01.02]])?
5. **Is a key shared or paired?** If two parties share it, it cannot prove to a third which of them wrote something ([[CRY-01.03]]).
6. **How do you know a public key belongs to that name?** If you cannot answer, a man in the middle is possible ([[CRY-01.03]]).
7. **Which parts are standard?** Replace anything home-made with a maintained library ([[CRY-01.05]]).

Worked through once on a real system, this list finds more weaknesses than any amount of staring at mathematics. Most breaks are a missing answer to question four or six.

#### A short practice run

A club wants members to vote by sending an email. Question 2 says the votes need confidentiality, integrity and authentication. Question 3 says a member may try to send two votes, or a stranger may forge one. Question 4 shows that no keys exist at all. Question 6 is unanswered. Each gap is a named problem, and each has a named tool: seal the vote, sign it, and publish the members' keys in a way they can check. A later topic shows that real voting needs much more than this.

<details class="answer">
<summary>A bus timetable is public. Which security promise still matters when it changes?</summary>

Passengers need to know that the update came from the operator and that the times arrived intact. Authentication and integrity matter even when every passenger is free to copy the timetable.
</details>

## Cheat card

| word | meaning |
|---|---|
| plaintext, ciphertext | readable and disguised forms |
| encrypt, decrypt | disguise and reveal |
| key | the secret value that controls a method |
| keyspace | all possible keys |
| symmetric | same key both ends |
| public key, private key | matched pair, one shareable |
| key exchange | make a shared secret in public |
| signature | proof made with a private key, checked with the public key |
| Eve, Mallory | listener, active attacker |
| Kerckhoffs | assume the method is known |

| attack | the attacker has |
|---|---|
| ciphertext only | ciphertexts |
| known plaintext | some matching pairs |
| chosen plaintext | pairs of their choosing |
| chosen ciphertext | answers about decryptions they choose |
| adaptive | chooses each next query after seeing the last |

| promise | tool family |
|---|---|
| confidentiality | encryption |
| integrity | hashes and seals |
| authentication | seals and signatures |
| non-repudiation | signatures |

**Terms to remember.** Unconditionally secure means unbreakable even with unlimited computing. Computationally secure means breaking it needs more than anyone has. Brute force means trying every key.

**The one-line habit.** For every claim of security, ask: against whom, doing what, and with which keys?

### Why this comes first

Every later topic assumes that these words are settled. When a lesson says a mode "gives no integrity", it means the second promise. When it says an attack is "chosen ciphertext", it means the fourth power on the list. If you find a later page hard to follow, return to the cheat card and check which word you were reading loosely.

The exit test for this topic is short. Take five situations from your own day, such as paying with a phone, logging in to a school portal, receiving a parcel code, updating an app and sending a photo to a friend. For each, name the promises that matter, the tool that would give them and the keys that would be needed. If you cannot name the keys, you have found something to read about next.

### Where the books disagree with habit

Older texts often treat integrity and authentication as optional extras added to encryption. Modern practice treats encryption without authentication as a mistake, because a changed ciphertext can be decrypted into something harmful without any warning. This track follows the modern view. The reasons become concrete in [[SYM-05]].

A second habit to drop is the wish for one word that means "safe". There is none. A system can be excellent at hiding content and useless at proving origin. Ask for each promise by name and you will not be fooled by a product that offers one and implies all four.

### Three extra questions

When the card above is not enough, three more questions finish most reviews. **What is the oldest data that must stay secret?** A record that matters for thirty years needs stronger choices than a ticket that expires tonight. **What happens when a key leaks?** You should be able to replace it without rebuilding the system. **Who checks?** A promise that nobody verifies is not being kept, so find the line of code or the person that rejects a bad signature, a changed seal or a wrong certificate.

A useful exercise after finishing the lessons is to write these three answers for a service you use. Where you cannot find the answer, say so plainly. Stating that you do not know is the first step of an honest review, and it is how experienced reviewers begin. The later topics give you the means to fill each gap, one primitive and one protocol at a time.

### How the lessons fit together

Read them in order the first time. The first gives the jobs, the second the key, the third the two families, the fourth the attacker and the fifth the shelves. Each leans on the ones before. On a later visit, go straight to the lesson that answers your question, using the list under "Use this when" above. Nothing in this topic needs mathematics beyond counting and remainders, so if a number looks unfamiliar, work the small example by hand and it will settle. Later topics ask for more, and each says so at the start.

One last habit is worth forming early. Keep a small notebook of attacks you read about, and for each one write which of the five attacker powers it used and which of the four promises it broke. After a dozen entries, patterns appear, and you will find that new stories stop surprising you.
