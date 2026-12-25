---
id: SEC-01.01
title: "What security protects"
level: L0
hard: false
prereqs: []
cues: ["what is computer security", "CIA triad", "confidentiality integrity availability", "asset threat vulnerability risk", "why would anyone attack me", "attacker motives", "cyber security basics", "risk assessment", "authentication versus authorisation", "denial of service", "ransomware", "trade off between security and convenience"]
---

> [!story] The shopkeeper's three worries
> A jeweller closes her shop for the night and asks herself three questions. Could someone read my account book and learn what my customers owe? Could someone change a figure in it so that I never notice? Could I arrive tomorrow and find the door jammed, unable to open for business? A thief who does any of these has hurt her, though only one of them involves taking anything away.

Those three worries are the whole of computer security in miniature. A program, a company or a person has things worth protecting, and each of those things can be seen by the wrong person, altered without permission or made unavailable when it is needed.

This lesson gives you the words used to talk about security and the habit of mind behind them. It is written from the side of the defender: the person who has to build and run something and keep it safe.

### The picture: three locks on one box

> [!picture] Secret, unchanged, reachable
> Every protected thing has these three properties to keep.
>
> | In the jeweller's shop | In a computer system |
> |---|---|
> | the account book, the stock | the **assets** |
> | nobody else reads the book | **confidentiality** |
> | no figure is altered unnoticed | **integrity** |
> | the shop can open in the morning | **availability** |
> | a weak back window | a **vulnerability** |
> | a burglar who might try it | a **threat** |
> | how likely, times how bad | the **risk** |
> | the bars fitted to the window | a **control** or countermeasure |
>
> **Where the picture breaks.** A burglar must stand in front of the shop. An attacker on a network can be anywhere, can try ten thousand windows a minute, and can copy the account book without removing it.

![A triangle whose corners are confidentiality, integrity and availability, with the asset in the middle.](img/triad.svg)

### The three goals

**Confidentiality** means information reaches only those who are allowed to have it. Medical records, private messages and passwords are obvious cases, but so is less dramatic data: which customers bought what, or when a house is empty.

**Integrity** means information and programs are not changed without permission, and that changes can be detected. A bank balance with an extra zero, a downloaded program with hidden additions and an exam mark quietly raised are all failures of integrity.

**Availability** means the service works when its users need it. A website flooded with fake requests, or files locked up by an attacker who demands money, fail here. The second is called **ransomware**.

Together they are often called the **CIA triad**. It is a checklist, not a law of nature. Some people add a fourth and fifth idea, being able to prove who did something, and privacy for the people the data is about.

> [!why] Why all three must be named
> Teams that think only about secrecy encrypt everything and then lose the only key, destroying availability. Teams that think only about keeping the site up allow anyone to edit the price of anything. Naming the three forces you to notice which one a proposed safeguard helps, and which one it harms.

#### Example: the same system, three failures

A school keeps marks online.

| what happens | which goal fails |
|---|---|
| a pupil reads other pupils' marks | confidentiality |
| a pupil changes their own mark | integrity |
| the site is down on the day results are due | availability |

One weakness, such as a teacher's password written on the desk, could lead to all three.

### Assets, threats, vulnerabilities and risk

Four words carry most security conversations.

An **asset** is something of value: data, money, a service, a reputation. Begin by listing these, because you cannot protect what you have not noticed.

A **threat** is something that could cause harm: a criminal, a dishonest insider, a careless colleague, a fire, a failing disk. Not every threat is a person with bad intentions.

A **vulnerability** is a weakness a threat can use: an unpatched program, a default password, a form that accepts anything, a habit of clicking.

**Risk** combines how likely the harm is with how bad it would be. It tells you where to spend effort.

#### Example: ranking risks

A small club keeps a members' list on a shared computer.

| what could go wrong | how likely | how bad | priority |
|---|---|---|---|
| the disk fails and there is no copy | likely over some years | bad | **high** |
| a member's address is emailed to the wrong person | fairly likely | moderate | medium |
| a foreign intelligence service breaks in | very unlikely | bad | low |

The first item needs a backup, which costs almost nothing. It beats every clever defence against the third. Good security is mostly the patient fixing of likely problems.

### Who attacks, and why

Attackers differ, and so do the defences that matter.

| who | what they want | how they usually work |
|---|---|---|
| automated criminals | money, from anyone | scan the whole internet for known weaknesses |
| fraudsters | your login or payment | convincing messages and fake sites |
| insiders | data they can already reach | using access they were given |
| activists | attention | defacing or overloading sites |
| skilled state groups | particular secrets | patient, targeted work |

A common mistake is to think "nobody would bother with me". Most attacks are not aimed at anyone in particular. A program tries every address on the internet for a particular old weakness, and takes whatever answers. Being small is no protection from a machine that does not know your size.

### Who you are, and what you may do

Two questions are asked at every door.

- **Authentication:** who are you? A password, a key or a fingerprint.
- **Authorisation:** are you allowed to do this? A rule about what that identity may see or change.

Passing the first says nothing about the second. A logged-in customer must still be stopped from reading another customer's order by changing the number in the address. Missing that check is one of the most common faults in web applications.

#### Example: the number in the address

A site shows an invoice at `/invoice/1041`. A customer types `/invoice/1042` and sees a stranger's invoice. The login worked perfectly. What was missing is a test, on the server, that invoice 1042 belongs to this customer. Hiding the link is no defence, because anyone can type an address.

### Security is a trade

Every safeguard costs something: money, time, speed or convenience. A door with five locks is safer and also gets propped open by people carrying boxes. A password rule so strict that nobody can remember the password produces passwords on sticky notes.

The aim is not perfect safety, which does not exist. It is to make the harm unlikely enough and small enough, at a cost that the people involved will actually pay. A defence that users work around is worse than a modest one they follow, because it looks like protection.

This is also why the people who use a system are part of its security. A warning that appears every five minutes teaches everyone to dismiss warnings, including the one that matters.

### Principles that have lasted

A few ideas, written down decades ago, still guide good design.

**Keep it simple.** Every feature is something that can go wrong. Code that does not exist cannot be attacked.

**Fail safe.** When something breaks, the result should be "no access", not "full access". A permissions check that crashes must not let the request through.

**Least privilege.** Give each person and program only the access its job needs, and only for as long as it needs it.

**Do not rely on secrecy of design.** Assume an attacker knows how your system works. The secret should be a key or a password, which can be changed, not the method.

**Trust nothing that arrives from outside** until it has been checked.

#### Example: failing safe

A door controlled by a computer loses power. A fire door should unlock, because lives matter more than property. A vault should stay locked. "Safe" depends on what is being protected, and the choice must be made on purpose, before the power fails.

### A word on law and ethics

Testing the security of a system you do not own or have permission to test is illegal in most countries, even when nothing is harmed. Learn on your own machines, on deliberately vulnerable practice systems made for the purpose, or in competitions. Defenders study attacks to stop them, and the line between the two is permission.

If you find a weakness in someone else's service by accident, do not explore further. Report it privately to the owner. Many organisations publish an address for exactly this.

### Privacy is related but different

Security asks whether only authorised people can reach data. **Privacy** asks whether they should have it at all, and what they may do with it. A company can guard your location history perfectly and still misuse it. Many countries have laws that require a purpose for collecting personal data, limit how long it is kept and give people the right to see or delete it.

For a programmer this becomes a set of plain habits. Collect only what a feature needs. Say what you collect in words people can follow. Delete it when the purpose ends. Each habit also shrinks the damage a break-in can do, so privacy and security usually pull in the same direction.

### Proving who did what

Some systems must be able to show afterwards what happened: who approved a payment, who changed a mark. A **log** that records the account, the action and the time does this, provided users cannot edit it. Without one, an incident becomes an argument. With one, it becomes a timeline.

#### Example: the shared password

Five people in an office share one administrator password. A file disappears. Every one of the three goals may still be met tomorrow, but nobody can say who did it, and when one of the five leaves, all must learn a new password. Separate accounts solve both problems at once, and each can then be given only the access that person needs.

### How defenders are judged

An attacker needs one way in. A defender has to think about all of them, and success looks like nothing happening. That makes security easy to neglect: the money spent on it seems wasted until the day it was not. It helps to describe each safeguard by the specific story it stops, such as "if a laptop is stolen, the disk cannot be read". People fund stories they can picture, and drop rules whose purpose nobody remembers.

### Common mistakes

> [!watch] Thinking security means encryption
> Encryption protects secrecy in transit and at rest. It does nothing against a stolen password or a missing permission check.

> [!watch] Believing you are too unimportant to attack
> Most attacks are automated and indiscriminate. Any reachable machine is tried.

> [!watch] Forgetting availability
> Data that is perfectly secret and permanently lost is a failure. Backups are a security control.

> [!watch] Confusing login with permission
> Knowing who someone is does not decide what they may do. Check both, on the server, every time.

> [!watch] Adding rules people cannot follow
> They will be bypassed quietly, and you will believe you are protected when you are not.

### Check yourself

<details class="answer">
<summary>Which goal does ransomware attack?</summary>

Mainly availability, because the files cannot be used. If the attacker also copies the data, confidentiality too.
</details>

<details class="answer">
<summary>What is the difference between a threat and a vulnerability?</summary>

A threat is what could cause harm. A vulnerability is the weakness it would use.
</details>

<details class="answer">
<summary>A program lets anyone who is logged in delete any post. Which of authentication and authorisation is broken?</summary>

Authorisation. The identity is known; the permission is not checked.
</details>

<details class="answer">
<summary>Why is "attackers do not know how our system works" a poor defence?</summary>

Designs leak and can be discovered. A secret that cannot be changed once known is not a secret worth relying on.
</details>

<details class="answer">
<summary>Give an example of a safeguard that protects one goal and harms another.</summary>

Locking an account after three wrong passwords protects confidentiality, but lets anyone lock you out on purpose, harming availability.
</details>

<details class="answer">
<summary>Why does risk include both likelihood and damage?</summary>

A terrible but almost impossible event may deserve less effort than a modest event that happens every week.
</details>

### Change one thing

Take the club's members list and add one fact: it now includes each member's medical notes. Predict what changes in the ranking. The same accidents are just as likely, but the damage from an address sent to the wrong person is now serious, and perhaps unlawful.

Nothing about the computer changed. The value of the asset did, and with it the amount of care it deserves. This is why security begins with knowing what you hold, and why keeping less data is one of the strongest defences there is.
