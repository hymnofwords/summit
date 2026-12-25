---
id: SEC-01.04
title: "Common attacks and the habits that stop them"
level: L1
hard: false
prereqs: [SEC-01.03]
cues: ["phishing", "social engineering", "malware", "ransomware", "software updates and patching", "injection attack", "input validation", "secrets in source code", "backups 3-2-1", "incident response", "what to do if hacked", "zero day", "denial of service"]
---

> [!story] The man with the clipboard
> A man in a reflective jacket walks into an office carrying a clipboard and a ladder. He says he is here about the network and is running late. Someone holds the door, because the ladder is heavy. Someone else shows him the cupboard with the equipment, because he sounds sure of himself. He has picked no lock. He has asked politely, at a busy moment, in a way that made refusing feel rude.

Many successful attacks look like this. They go around the technical defences by persuading a person, or by using a weakness that was announced long ago and never repaired. That is good news, because the habits that stop them are within anyone's reach.

This lesson surveys the attacks you are most likely to meet, how each works in outline, and what reliably defends against it.

### The picture: a chain with several links

> [!picture] An attack needs every step to succeed
> The defender needs to break only one.
>
> | The visitor | The attack |
> |---|---|
> | the jacket and clipboard | a message that looks official |
> | the busy moment | urgency: "within the hour or your account closes" |
> | someone holds the door | a person clicks or types a password |
> | the equipment cupboard | wide access from one account |
> | walking out with a box | data copied or locked |
> | a signing-in book and an escort | logging and least privilege |
>
> **Where the picture breaks.** A visitor can try one office a day. A message can be sent to a million people at once, and it needs only a few of them to be tired.

![A chain from a fake email to data taken, with a defence under each link.](img/chain.svg)

### Persuading people

**Social engineering** means getting a person to do the attacker's work. Its commonest form is **phishing**: a message that imitates a bank, an employer or a delivery firm and leads to a fake page or a harmful file.

The signs are less about spelling than about pressure and direction.

| sign | why it matters |
|---|---|
| urgency or threat | it discourages checking |
| a request for a password, code or payment | real services rarely ask this way |
| a link whose real address differs from its text | the destination is what counts |
| an unexpected attachment | opening it may run something |
| a change of bank details by email | a very common fraud against businesses |

**The defence is a second channel.** Do not reply to the message and do not use its links or numbers. Contact the organisation by a route you already know. Go to the site by typing its address.

#### Example: reading a link

Which of these belongs to `example.com`? Imagine each one with the usual secure scheme in front.

```text
example.com/login
example.com.account-check.net/login
login.example.com/
```

The first and third do. The second belongs to `account-check.net`. Read the host name from the **right**: the last two parts before the first single slash usually name the owner. Attackers put the familiar name on the left, where the eye goes first.

A password manager helps here. It fills a password only on the address where it was saved, so its silence on a look-alike page is a warning.

Training helps, but no amount of it makes people perfect. A good organisation also limits what one mistake can cause, and makes reporting a mistake easy and free of blame. A person who fears punishment stays silent, and silence gives the attacker days.

### Malicious software

**Malware** is any program that acts against its user's interest.

| kind | what it does |
|---|---|
| trojan | pretends to be something useful |
| worm | spreads by itself across a network |
| ransomware | encrypts files and demands payment |
| spyware or keylogger | records what you do and type |
| botnet client | lets someone command your machine as one of many |

Defences: install software only from sources you trust, keep the system updated, do not run everyday work as an administrator and keep backups that malware cannot reach.

### Unpatched software

When a flaw in a program is found and fixed, the fix announces where the flaw was. From that day, attackers know what to look for, and they scan for machines that have not updated.

A flaw used before its maker knows of it is called a **zero day**. These are rare and valuable. Far more harm comes from flaws whose fixes have been available for months.

> [!why] Why updating quickly matters so much
> Before a fix, few attackers know the flaw. After a fix, everyone can learn it by comparing the old and new versions. The safest time to be unpatched is over the moment the patch is published.

Turn on automatic updates where you can, including on routers and phones, and retire software that no longer receives them.

### Injection

Many faults in programs come from one mistake: **data is treated as instructions**.

In **SQL injection**, text typed into a form is pasted into a database query and changes what the query does. In **command injection** it reaches a shell. In **cross-site scripting** it reaches a browser as code.

The defence is the same in each: keep instructions and data separate.

| place | safe method |
|---|---|
| database query | parameters or prepared statements |
| operating system command | pass arguments as a list; avoid the shell |
| web page | let the template system encode text |
| file path | check that the result stays inside the allowed folder |

**Validate** input as well: state what is allowed, such as "a whole number from 1 to 100", and reject everything else. A list of forbidden things is always incomplete.

#### Example: the safe query

```python
# unsafe: the name becomes part of the statement
db.execute("SELECT * FROM users WHERE name = '" + name + "'")

# safe: the name stays a value
db.execute("SELECT * FROM users WHERE name = ?", (name,))
```

With the second form, a name containing quotes and keywords is only a strange name.

### Leaked secrets

Programs need keys and passwords to reach databases and services. Written into source code, they travel with every copy of it, and remain in the history after being deleted. Automated scanners find secrets in public repositories within minutes.

Keep secrets in environment variables or a secrets store, exclude their files from version control and, if one leaks, **replace it**. Deleting it from the latest version does not un-publish it.

### Overload

A **denial of service** attack floods a service with more than it can handle, often from many hijacked machines at once. Small operators cannot out-muscle a large flood and rely on their hosting provider or a protective network. Within a program, limit request rates, set time limits and refuse oversized input.

### Backups

A backup is the defence that works when the others have failed. A common rule is **3-2-1**: three copies, on two different kinds of storage, with one somewhere else. At least one copy should be offline or unable to be altered, or ransomware will encrypt it along with the original. Test restoring.

### When something has gone wrong

Calm and order matter more than speed of typing.

1. **Contain.** Disconnect the affected machine from the network. Do not wipe it yet.
2. **Change credentials** from a different, clean device, starting with email, since it resets everything else.
3. **End other sessions** and remove unknown devices and forwarding rules.
4. **Record** what you saw and when.
5. **Tell** those who need to know, including people whose data may be affected. Many places require this by law.
6. **Restore** from a backup made before the trouble.
7. **Learn:** find the link in the chain that should have held.

#### Example: the mail account

A friend reports odd messages from your address. Change the password from another device and turn on a second factor. Then look for a forwarding rule: attackers often add one so that reset links continue to reach them after the password changes. Skipping that step undoes all the rest.

### Public networks

On a shared network, others may be able to see which servers you contact, and a hostile network can try to send you to imitation sites. Encrypted connections protect the content, so the main rules are to heed certificate warnings and to avoid installing anything a network's sign-in page offers. A virtual private network moves your trust from the local network to the provider of the tunnel, which is a choice rather than a cure.

### Lost and stolen devices

A laptop left on a train is a security incident. Full disk encryption makes the files unreadable without the password, and it is built into modern operating systems and phones. Set a screen lock with a short delay, know how to erase the device remotely and keep nothing on it that exists nowhere else.

#### Example: thinking like the chain

A small business receives an email from a known supplier: "our bank details have changed". The message is well written and quotes a real order number, because the supplier's mail account has been broken into. The sender address is genuine. No filter catches it.

What breaks the chain is a rule: any change of payment details is confirmed by telephoning a number already on file. The rule costs two minutes and does not ask anyone to spot a forgery. Good procedures protect people on the days when their judgement is not at its best.

### What to watch for afterwards

Signs of a break-in are often quiet: logins from unfamiliar places, new forwarding rules, programs that start by themselves, a sudden rise in outgoing traffic or files with strange new endings. Turn on the login alerts that services offer. They cost nothing and shorten the time an intruder has to act.

### Where to learn by doing

Reading about attacks is not the same as seeing one. Several projects provide deliberately weak applications that you run on your own computer and attack legally, and "capture the flag" competitions set puzzles built for the purpose. Fixing a flaw you have just exploited teaches the defence better than any list. Keep such practice programs off public networks, since they are weak on purpose.

### Attacks on the people around you

Criminals also use what is public. A post about a holiday tells them when a house is empty, and a staff page with names and roles helps them write a convincing message from "the manager". Ask a caller to prove who they are, even when they know details about you, because details are easy to collect. A family can agree a simple word to use when one of them rings asking for money in an emergency, which defeats a forged voice as well as a forged message.

### Common mistakes

> [!watch] Trusting the sender name
> The displayed name and even the address can be forged. Judge the request, and check it by another route.

> [!watch] Postponing updates
> Published fixes tell attackers where to look.

> [!watch] Filtering out bad input instead of separating data from code
> There is always one more trick. Use parameters and encoding.

> [!watch] Committing a key and then deleting it
> It is still in the history and may already be copied. Revoke it.

> [!watch] Keeping the only backup on the same machine
> Whatever destroys the original destroys the copy.

### Check yourself

<details class="answer">
<summary>Which site does bank.example.secure-login.org/ belong to?</summary>

`secure-login.org`. Everything to the left of it is chosen by its owner.
</details>

<details class="answer">
<summary>What one idea do SQL injection and cross-site scripting share?</summary>

Data supplied by a user is treated as instructions.
</details>

<details class="answer">
<summary>Why is a zero day less of a daily threat than an old unpatched flaw?</summary>

Zero days are rare and costly to find. Old flaws are widely known and easy to use against anyone who has not updated.
</details>

<details class="answer">
<summary>What does 3-2-1 mean?</summary>

Three copies, on two kinds of storage, one of them elsewhere.
</details>

<details class="answer">
<summary>After a key is pushed to a public repository, what must be done?</summary>

Revoke it and issue a new one. Removing the file is not enough.
</details>

<details class="answer">
<summary>Why should incident reporting be free of blame?</summary>

So that people report at once. Early knowledge limits damage.
</details>

### Change one thing

In the chain, suppose the person is fooled and types the password, but the account uses a hardware key as a second factor. Predict how far the attacker gets. They hold a correct password and still cannot log in. The chain breaks at the third link.

Now imagine the same person had also approved a surprise "sign in?" request on their phone, to make it stop buzzing. A weaker second factor can be talked past. Choose defences that do not depend on someone being alert at the worst moment, and tell people that refusing a surprise request is always the right answer.
