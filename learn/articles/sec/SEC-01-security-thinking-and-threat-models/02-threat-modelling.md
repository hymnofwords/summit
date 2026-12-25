---
id: SEC-01.02
title: "Threat modelling: finding problems before attackers do"
level: L1
hard: false
prereqs: [SEC-01.01]
cues: ["threat model", "STRIDE", "trust boundary", "attack surface", "data flow diagram", "defence in depth", "least privilege", "security review of a design", "what could go wrong", "spoofing tampering repudiation", "zero trust", "secure by design"]
---

> [!story] The walk round the house
> Before a long journey a man walks round his house as though he meant to break into it. The front door is solid. The kitchen window does not latch. The spare key is under the only flowerpot. The ladder lies in the garden, right below the open bathroom window. None of this needed a burglar to discover. It needed twenty minutes and the willingness to look at his own home with another person's eyes.

A **threat model** is that walk, done for a system. It is a short, structured answer to four questions:

1. What are we building?
2. What can go wrong?
3. What are we going to do about it?
4. Did we do a good job?

It needs no special tools. A whiteboard and an hour are enough for most programs, and the best time is before the code is written, when changing a design costs a conversation and not a rewrite.

### The picture: walking the fence

> [!picture] Draw it, mark the crossings, question each one
> Most trouble enters where trust changes.
>
> | On the walk | In the model |
> |---|---|
> | the plan of the house | a **data flow diagram** |
> | doors and windows | the **attack surface**: every place input enters |
> | the garden fence | a **trust boundary** |
> | trying each latch | asking the threat questions at each crossing |
> | fitting a lock | a **mitigation** |
> | deciding the shed is not worth a lock | **accepting** a risk |
>
> **Where the picture breaks.** A house changes slowly. Software changes every week, and a new feature can add a window that nobody walked past.

![A visitor sends requests to a web server, which queries a database. Dashed lines mark the two trust boundaries.](img/boundary.svg)

### Step 1: draw what you are building

Draw the parts and the data that moves between them. Include people, programs, stores and outside services. Keep it to one page.

Then draw a dashed line wherever the level of trust changes. Between the public and your server is one such line. Between your server and your database is another. Between your program and a library you downloaded is a third, easily forgotten.

Everything crossing a line towards the more trusted side must be treated as hostile until checked. That includes hidden form fields, cookies, file names, message headers and anything a mobile app sends. A user controls all of them, whatever your own app normally puts there.

> [!why] Why the checking must happen on the trusted side
> A check in the browser helps an honest user notice a typing mistake. It protects nothing, because an attacker can send any request directly, without your page. Only a check on a machine the attacker does not control can be relied upon.

### Step 2: ask what can go wrong

A blank page is hard to fill, so use a list of kinds of threat. A widely used one is remembered as **STRIDE**.

| letter | threat | breaks | example question |
|---|---|---|---|
| S | spoofing | authentication | can someone pretend to be another user? |
| T | tampering | integrity | can data be changed on the way or in storage? |
| R | repudiation | accountability | could someone deny doing it, with no record? |
| I | information disclosure | confidentiality | can the wrong person read it? |
| D | denial of service | availability | can someone make it unusable? |
| E | elevation of privilege | authorisation | can an ordinary user gain more power? |

Go to each arrow that crosses a boundary and ask all six. Most questions have a quick answer. A few produce a long silence, and those are the findings.

#### Example: a comment box

A site lets visitors post comments that others read.

| threat | what it looks like | mitigation |
|---|---|---|
| spoofing | posting under another person's name | require login; take the name from the session |
| tampering | editing someone else's comment | check ownership on the server |
| repudiation | "I never wrote that" | keep a log with account and time |
| disclosure | error message reveals the database layout | show a plain message; log the detail |
| denial of service | ten thousand comments a minute | limit the rate per account and address |
| elevation | a comment containing script runs in a moderator's browser | treat comments as text; encode on output |

Six rows, perhaps fifteen minutes, and the design now has five requirements that nobody had written down.

The last row deserves a word. If a comment is inserted into a page as raw HTML, a visitor can post a script that runs in every reader's browser, with their access. This is called **cross-site scripting**. The defence is to make sure text is always displayed as text.

### Step 3: decide what to do

For each finding there are four honest choices.

| choice | meaning | example |
|---|---|---|
| mitigate | reduce the likelihood or the damage | add a rate limit |
| eliminate | remove the feature or the data | stop storing card numbers |
| transfer | give it to someone better placed | use a payment provider |
| accept | decide it is small enough and record that | a public page can be scraped |

Eliminating is underrated. Data you do not hold cannot leak, and a feature you do not ship cannot be abused.

Accepting is legitimate when it is deliberate and written down with a reason. Ignoring a problem is not the same thing.

### Step 4: check

Turn each mitigation into something testable. "Users cannot edit others' comments" becomes a test that logs in as one user, tries to edit another's comment and expects to be refused. A threat model that produces no tests or tasks was only a discussion.

Revisit it when the design changes: a new outside service, a new kind of user, a new place where data is stored.

### Defence in depth

Any single safeguard can fail. A firewall rule is mistyped, a password leaks, a library has a flaw. **Defence in depth** means arranging several safeguards so that one failure is not a disaster.

![Concentric layers around the data: network filter, login, permissions and encryption, with backups to the side.](img/layers.svg)

The layers should fail independently. Two locks that open with the same key are one lock. A backup stored on the same machine disappears with it.

Think also about **detection**. Prevention sometimes fails, so keep logs, watch for unusual activity and know who is to be told. A break-in found in an hour costs far less than one found a year later.

#### Example: assume the password is stolen

Suppose an attacker has a staff member's password. What stands between them and the data?

A second factor at login stops most such attempts. If they get past it, least privilege limits what that account can reach. If they reach something, logs and alerts show an unusual download at three in the morning. And if they destroy it, a backup kept apart restores it. Four chances, none of which needed to be perfect.

### Least privilege

Give every person, program and process only the rights its task needs.

- The web application connects to the database with an account that cannot delete tables.
- A tool that only reads reports has read access only.
- A phone app that edits photos has no reason to read your contacts.
- Administrators use an ordinary account for ordinary work.

When something is compromised, and eventually something is, the damage is limited to what that one identity could do.

A related idea, often called **zero trust**, says that being inside the network should earn nothing by itself. Each request is authenticated and authorised wherever it comes from. The older model of a hard outer wall around a soft trusting inside fails completely the first time anything gets in.

### The supply chain

Most programs are mostly other people's code. A library you include runs with your program's full rights. Keep a list of what you depend on, update it when flaws are fixed, prefer well maintained packages and be suspicious of a new package with a name very like a popular one.

#### Example: the forgotten component

A service was written carefully and reviewed. It used a logging library that nobody had looked at in years. When a serious flaw in that library became public, attackers did not need to find any weakness in the service's own code. The teams that recovered quickly were the ones that already knew which of their systems used it. An inventory is dull work that pays off on the worst day.

### A second worked model: a school results site

**What are we building?** Teachers upload marks through a web page. Pupils log in and read their own. A database stores both.

**Trust boundaries:** pupil to server, teacher to server, server to database.

| finding | letter | decision |
|---|---|---|
| a pupil guesses a teacher's password | S | require a second factor for teachers |
| a pupil changes the id in the address and reads another's marks | I | check ownership on every request |
| a teacher alters marks after publication and denies it | R | keep a change log that teachers cannot edit |
| the site fails on results day under load | D | test with many users; serve a static summary page |
| the upload form accepts a file that the server then runs | E | accept only the expected format; never execute uploads |
| marks are read from a stolen backup | I | encrypt backups and restrict who can restore them |

Notice how the decisions differ. Some add a control, one changes how the data is served and one restricts a habit of the staff. None required unusual technology.

#### Example: turning a finding into a test

"Pupils read only their own marks" becomes: log in as pupil A, request pupil B's record, expect a refusal. The test runs with all the others on every change. A year later, when someone adds a mobile interface and forgets the check, the test fails before the release.

### Thinking like the other side

A useful exercise is to write an **abuse case** beside each ordinary use case. The use case says "a member resets a forgotten password". The abuse case says "a stranger resets a member's password". Listing what the stranger needs, and checking that the design denies it, often finds more than any list of threat names.

Ask also what an attacker gains. A feature that lets people send messages to any address is worth a lot to someone sending junk, even though nothing of yours is stolen. Free computing, free storage and a trusted sender name are all assets that can be abused.

#### Example: the free invitation

An application lets users invite friends by email, with a personal note. An abuse case: a fraudster writes a note containing a harmful link and invites thousands of strangers, and the mail arrives from your reputable address. Mitigations follow naturally: limit invitations per day, remove links from notes and watch for sudden bursts. Each of these costs an hour to build and is awkward to add after the damage is done.

### When the model meets real life

Teams often ask how much is enough. A good rule is to stop when new questions keep producing answers you have already written. Spend longer where the assets are more valuable and where strangers can reach. A small internal script may need five minutes, and a system holding money or health records deserves several sessions with people who know different parts of it.

### Writing it down

A useful threat model is short. It holds the diagram, a table of findings with the choice made for each, who will do the work and the assumptions you relied on, such as "the hosting provider secures the physical machines". Assumptions matter, because when one stops being true the model must change.

### Common mistakes

> [!watch] Modelling only outside attackers
> Insiders, stolen accounts and ordinary mistakes cause a large share of harm.

> [!watch] Trusting data because your own app sent it
> The attacker does not have to use your app. Check on the server.

> [!watch] Doing the exercise once
> A model of last year's design protects last year's system.

> [!watch] Producing a long list with no decisions
> Each finding needs a choice and an owner, or it will be rediscovered in an incident.

> [!watch] Relying on one strong wall
> When it fails there is nothing behind it. Plan for the day it does.

### Check yourself

<details class="answer">
<summary>What are the four questions of threat modelling?</summary>

What are we building, what can go wrong, what will we do about it and did we do a good job.
</details>

<details class="answer">
<summary>What is a trust boundary?</summary>

A line in the design where data passes between parts that are trusted to different degrees.
</details>

<details class="answer">
<summary>Which STRIDE letter covers a user gaining administrator rights?</summary>

E, elevation of privilege.
</details>

<details class="answer">
<summary>Why is a price sent in a hidden form field dangerous?</summary>

The user can change it. The server must look up the price itself.
</details>

<details class="answer">
<summary>Name the four ways to treat a risk.</summary>

Mitigate, eliminate, transfer and accept.
</details>

<details class="answer">
<summary>How does least privilege limit the damage of a stolen password?</summary>

The thief can do only what that account was allowed to do.
</details>

### Change one thing

In the comment box, remove the need to log in: anyone may post. Predict which rows of the table change most. Spoofing becomes trivial to carry out, repudiation cannot be answered and flooding gets easier, because there is no account to limit.

One convenience for visitors reopened half the table. That may still be the right choice, with moderation before publication as a mitigation. The point of the model is that the price of the choice is now visible when it is made, to the people who have to make it.
