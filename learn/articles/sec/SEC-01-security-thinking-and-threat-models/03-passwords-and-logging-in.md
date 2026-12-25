---
id: SEC-01.03
title: "Passwords and logging in"
level: L1
hard: false
prereqs: [SEC-01.02]
cues: ["password hashing", "salt", "why not store passwords in plain text", "bcrypt argon2 scrypt PBKDF2", "two factor authentication", "multi factor", "password manager", "credential stuffing", "brute force guessing", "passkeys", "session cookie", "how to store passwords", "password strength entropy"]
---

> [!story] The cloakroom ticket
> A careful cloakroom does not keep a list of which coat belongs to whom. It tears a ticket in two, hangs one half on the coat and gives you the other. To claim the coat you show a half that fits. A thief who reads every half hanging on the rail learns very little, because he cannot make the matching half from it. The cloakroom can check your claim without ever having held the thing that proves it.

A website that lets you log in faces the same puzzle. It must recognise your password when you type it, and it must not be a disaster if its records are copied, which happens to organisations large and small every year.

The answer is that a well built service does not store your password at all. This lesson explains how that works, what makes a password hard to guess, and why a second factor changes the game.

### The picture: a one-way machine

> [!picture] Grind it, keep the powder
> Passwords go in one side only.
>
> | The idea | The mechanism |
> |---|---|
> | a machine that cannot be run backwards | a **hash function** |
> | the powder that comes out | the **hash** or digest |
> | the same input gives the same powder | how login is checked |
> | a pinch of something unique added to each | the **salt** |
> | a machine that is deliberately slow | a **password hashing** method |
> | a second, separate thing you must also show | **multi-factor authentication** |
>
> **Where the picture breaks.** Grinding suggests that nothing can be learnt from the powder. An attacker who can guess the input can grind each guess and compare. The defence is to make guessing hopeless or slow.

![At sign up the password and salt are hashed and only salt and hash are stored. At login the same steps are repeated and compared.](img/passwords.svg)

### Why never to store the password

Suppose a site keeps a table of names and passwords. Anyone who copies the table, by a flaw in the site, a lost backup or a dishonest employee, can log in as every user. Worse, many people use the same password elsewhere, so the harm spreads to their mail and their bank.

Encrypting the column is not enough. Encryption can be reversed with the key, and a system that can reverse it usually has the key close by.

### Hashing

A **cryptographic hash function** takes any input and produces a fixed-length result with three useful properties:

- the same input always gives the same output;
- the input cannot practically be recovered from the output;
- changing one letter changes the output completely.

At sign up the service stores the hash. At login it hashes what you typed and compares. It never needs to keep the password, and it cannot tell you what it was. A site that can email your old password back to you is storing it wrongly.

### Why hashing alone is not enough

An attacker with the table does not reverse the hashes. They guess: hash a likely password, look for it in the table and repeat, billions of times. People choose from a small set of favourites, so this works frighteningly well.

Two further measures are needed.

**A salt** is a random value, different for every account, stored beside the hash and mixed with the password before hashing. Two users with the same password now have different hashes. The attacker cannot compute one guess and compare it against every row, and tables of hashes prepared in advance become useless.

**Slowness.** Ordinary hash functions are designed to be fast, which is right for checking files and wrong here. Password hashing methods such as **Argon2**, **scrypt**, **bcrypt** and **PBKDF2** are deliberately expensive, with a setting that can be raised as computers get faster. A login that takes a tenth of a second is unnoticeable to a user and ruinous for someone trying billions.

> [!why] Why the salt need not be secret
> Its job is not to hide anything. It is to make each account a separate puzzle. An attacker who knows the salt must still run a separate search for that one account, which is the whole point.

#### Example: what the difference amounts to

Suppose an attacker can compute 10 billion fast hashes per second, or 10 thousand slow ones. How long to try a list of 100 million common passwords against one account?

| method | rate | time for the list |
|---|--:|--:|
| a fast hash | 10 000 000 000 per second | 0.01 seconds |
| a slow password hash | 10 000 per second | 10 000 seconds, nearly 3 hours |

With salts, the three hours must be spent **again for every account**. Figures vary with hardware, but the ratio is what matters.

Do not write this yourself. Every common language has a tested library. Designing your own is one of the classic ways to get security wrong.

### What makes a password strong

A password is strong when it is hard to **guess**, which mostly means long and unpredictable.

If characters are chosen at random, the number of possibilities is the size of the alphabet raised to the length.

| choice | possibilities |
|---|--:|
| 8 small letters | about 209 billion |
| 8 from about 95 printable characters | about 6.6 × 10^15 |
| 16 small letters | about 4.4 × 10^22 |
| 5 words chosen at random from 7776 | about 2.8 × 10^19 |

Length wins over odd symbols. `Tr0ub4dor!` looks complicated but follows patterns that guessing programs try early: a word, a few swaps, a mark on the end. Several unrelated words picked **at random** are both stronger and easier to remember. A sentence from a film is not random.

Good rules for a service: allow long passwords, do not force particular symbols, refuse passwords that appear in known leaked lists and do not demand regular changes without a reason, which pushes people to `Summer2026`, then `Autumn2026`.

### Reuse and stuffing

The greatest risk for most people is not guessing but **reuse**. When one site leaks, attackers try the same email and password everywhere. This is called **credential stuffing**, and it is automated.

A **password manager** stores a different long random password for each site, so that one leak opens one door. You remember one strong passphrase to open the manager.

### More than one factor

Factors are different kinds of proof.

| kind | examples |
|---|---|
| something you know | password, PIN |
| something you have | phone, hardware key |
| something you are | fingerprint, face |

Using two different kinds means a stolen password is not enough.

| second factor | strength |
|---|---|
| code by text message | much better than none; numbers can be hijacked |
| code from an authenticator app | better; can still be typed into a fake site |
| hardware key or passkey | strongest; it refuses to answer a site with the wrong address |

**Passkeys** replace the password altogether. Your device holds a private key and proves possession of it without sending it. The service stores only the matching public key, which is useless to a thief, and the key will not work on an imitation site.

### Guessing against the login page

Besides stealing the table, attackers try passwords at the front door. A service should slow or block repeated failures. Be careful that the block cannot be used to lock out a real user on purpose. A growing delay per account and limits per address are common.

Error messages should not say which part was wrong. "No such user" helps an attacker find which accounts exist.

### After login: sessions

Checking a password on every request would be slow and would mean sending it again and again. Instead the server issues a random **session token**, usually in a cookie, and remembers who it belongs to.

That token now works like the password, for as long as it lasts. So it should be long and random, sent only over HTTPS, hidden from scripts, expired after a time and destroyed at logout.

#### Example: the forgotten password link

A reset link is another door into the account, so it needs the same care. A good one contains a long random token, works once, expires within an hour and is stored by the server only as a hash. A link that contains just the user's number lets anyone reset anyone's password by changing it.

"Secret questions" such as a mother's maiden name are weak: the answers can often be found, and they cannot be changed.

### Checking a login, step by step

The server receives a name and a password over an encrypted connection. It looks up the record for that name and reads the salt, the stored hash and the cost setting. It hashes the typed password with that salt and cost, and compares the two results using a library function that takes the same time whether they differ early or late. Only then does it create a session.

Two details matter. The comparison should not stop at the first differing byte, since the time taken would leak information. And when the name does not exist, a careful server still spends a similar time, so that an attacker cannot learn which names are real by timing the answers.

#### Example: raising the cost later

Computers get faster, so the work setting chosen today becomes too cheap. The service cannot rehash stored passwords, because it does not have them. It can do so at the next successful login, when the typed password is briefly available: check it against the old record, then store a new hash at the higher cost. Over a few months the active accounts upgrade themselves without anyone noticing.

### Signing in through another service

Many sites offer "sign in with" a large provider. The site never sees your password. The provider checks it and hands the site a signed statement saying who you are. The standards behind this are called **OAuth** and **OpenID Connect**. It spares users another password and spares the site the duty of storing one. The trade is that the provider now stands between you and the account, and losing it can mean losing access to many sites at once.

### Recovery is the soft spot

The strongest login is worth little if "I forgot" is easy to abuse. Attackers ring help desks, pretend to have lost their phone and ask for the second factor to be removed. Decide in advance how identity will be checked in that situation, keep printed recovery codes for your own important accounts and treat a request to change the recovery address as seriously as a login.

### Common mistakes

> [!watch] Storing passwords as plain text or with a fast hash
> Use a slow password hashing method with a salt, from a maintained library.

> [!watch] Using one salt for every account
> One guess can again be compared with every row. The salt must differ per account.

> [!watch] Believing symbols matter more than length
> A short password with symbols falls sooner than a long random one without.

> [!watch] Reusing passwords
> Your security becomes that of the weakest site you ever registered with.

> [!watch] Logging passwords by accident
> Request logs that record whole form submissions quietly create a plain text list.

### Check yourself

<details class="answer">
<summary>Why can a well built site not tell you your old password?</summary>

It stores only a salted hash, which cannot be turned back into the password.
</details>

<details class="answer">
<summary>Two users choose the same password. Are their stored hashes equal?</summary>

Not if each has its own salt.
</details>

<details class="answer">
<summary>Why should password hashing be slow?</summary>

One slow check is unnoticeable to a user, while an attacker making billions of guesses is slowed enormously.
</details>

<details class="answer">
<summary>What is credential stuffing?</summary>

Trying leaked email and password pairs on other sites, relying on reuse.
</details>

<details class="answer">
<summary>Why is a passkey resistant to fake login pages?</summary>

It is bound to the real site's address and will not answer a different one.
</details>

<details class="answer">
<summary>Is a password plus a PIN two factor authentication?</summary>

No. Both are things you know.
</details>

### Change one thing

In the table of rates, keep the slow hash but remove the salt, with one million accounts in the table. Predict how the work changes. One pass through the list now tests every account at once. Three hours of work attacks a million people, where before it attacked one.

The salt is a few random bytes and costs almost nothing. Its effect is to multiply the attacker's work by the number of accounts, which is a remarkable return for one line of design.
