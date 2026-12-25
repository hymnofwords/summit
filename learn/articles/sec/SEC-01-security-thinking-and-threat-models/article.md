## The 60-second version

Security protects **assets** against three failures: being seen by the wrong people, being changed without permission, and not being there when needed. These are **confidentiality**, **integrity** and **availability** ([[SEC-01.01]]).

Work out what can go wrong before an attacker does. Draw the system, mark where trust changes, and question every crossing. Fix, remove, hand over or knowingly accept each risk ([[SEC-01.02]]).

- Never store passwords. Store a salted result of a slow hash, and add a second factor ([[SEC-01.03]]).
- Most harm comes from fooling people and from old unpatched flaws. Separate data from instructions, update promptly and keep backups that cannot be altered ([[SEC-01.04]]).
- Give every person and program the least power that does its job.
- Use several independent defences, because any one of them will fail some day.

The defender's habit is a single question asked often: if this part failed or lied, what would happen next?

## Use this when

**You are designing anything that stores data or accepts input.** Spend an hour on a threat model before writing code ([[SEC-01.02]]).

**You are adding a login.** Use a maintained library for password hashing and sessions, and check permissions on every request ([[SEC-01.03]]).

**You receive a message asking for urgent action.** Check it by a route you already know ([[SEC-01.04]]).

**You are deciding what to protect first.** Rank by how likely and how bad ([[SEC-01.01]]).

**Something has already gone wrong.** Contain, change credentials from a clean device, record and restore ([[SEC-01.04]]).

**You are choosing a library or a service.** Ask who maintains it, how quickly flaws are fixed and what access it will have inside your program ([[SEC-01.02]]).

**Someone proposes collecting more personal data.** Ask what it is for and how long it is needed. Data never collected cannot be lost ([[SEC-01.01]]).

**Not this topic:** how encryption and hashing work inside, secure network protocols, and attacks on web applications and programs each have their own topic in Security & Cryptography. How a secure web connection is set up is in [[NET-01]].

### What are we protecting in a gradebook?

A teacher worries about losing grades. A student worries about classmates seeing them. Another worries that a submitted mark might change. Are these three versions of the same risk?

A backup helps recover missing grades. Access rules limit who can see them. A record of edits helps explain changes. Start with the person and the outcome they need, then match the safeguard to that outcome. A perfectly restored gradebook could still be visible to the wrong audience.

## When you're stuck on a problem like this

1. **List the assets.** What would hurt to lose, leak or have altered? ([[SEC-01.01]])
2. **Draw the data flow** on one page and mark the trust boundaries ([[SEC-01.02]]).
3. **At each crossing, run STRIDE:** spoofing, tampering, repudiation, disclosure, denial of service, elevation.
4. **Ask who is allowed** to perform each action, and where that is checked ([[SEC-01.01]]).
5. **Look at every input.** Is it ever treated as part of a command, a query or a page? ([[SEC-01.04]])
6. **Find the secrets.** Where are keys and passwords kept, and who can read them? ([[SEC-01.03]])
7. **Assume one defence fails** and see what remains.
8. **Turn findings into tests and tasks** with an owner.

### Three small cases

**A user sees another user's order by changing a number.** The server checks login and forgets ownership. Check, for every record, that it belongs to the requester.

**A database backup is found in a public folder.** It contains everything the database did. Protect copies as carefully as originals, and keep only what you need.

**Accounts are broken into although the site was never breached.** The passwords were reused from elsewhere. Offer a second factor and refuse known leaked passwords.

**A small shop's computer asks for payment to unlock its files.** Disconnect it, keep the evidence and restore from a backup that was not attached. Then find how the program got in, or it will happen again.

**A new feature lets users upload pictures.** Uploads are input. Limit the size, check that the content really is a picture, store it outside the program's folder under a new name and never run it.

### Questions to ask of any design

| question | what a weak answer looks like |
|---|---|
| Who can call this? | "only our app will" |
| What if they call it a million times? | "they will not" |
| What if the value is not what we expect? | "it always is" |
| Where is the permission checked? | "the button is hidden" |
| How would we know it was abused? | "someone would complain" |
| How do we undo it? | "we would have to think" |

Each weak answer describes hope where a mechanism is needed. Replace it with something the system enforces or records.

### A first hour with any system

Spend the first fifteen minutes listing what it holds and who would want it. Spend the next fifteen drawing it. Use the third quarter to question each place where input arrives. Use the last to write the three changes that would reduce the most risk for the least effort, and give each one an owner and a date. This is not a full audit, and it routinely finds something worth fixing.

### Using the lessons at work

Raise security early and in concrete terms. "Anyone who changes the number can read other people's invoices" gets a fix scheduled. "Our security is weak" starts an argument. Bring the story, the likely damage and a proposed change together.

When someone reports a flaw, thank them, confirm it, fix it and tell them when it is done. A team that reacts with blame or silence will hear about the next one from an attacker.

Write down decisions to accept a risk, with the date and the reason. Circumstances change. A risk that was sensible for a private prototype may be reckless once the public arrives, and the record is what prompts someone to look again.

### For your own accounts

Five steps cover most of the risk to an ordinary person: use a password manager; turn on a second factor for email first; keep devices updated; keep a backup somewhere else; and be slow with any message that hurries you.

## Cheat card

| word | meaning |
|---|---|
| asset | something worth protecting |
| threat | what could cause harm |
| vulnerability | a weakness it could use |
| risk | likelihood together with damage |
| authentication | proving who you are |
| authorisation | deciding what you may do |
| trust boundary | where the level of trust changes |
| salt | a random value unique to each account |
| phishing | a message that imitates someone you trust |
| patch | a fix for a flaw |

**Design principles.**

- Keep it small and simple.
- Fail closed, unless a life depends on failing open.
- Least privilege.
- Check on the trusted side.
- Do not invent your own cryptography.
- Keep less data.

**STRIDE** in one line: pretend, alter, deny, leak, flood, gain power.

**Permission.** Practise only on systems you own or are allowed to test.

**Check you have it.** You should be able to name the three goals, explain why a salt is needed, say which of two links belongs to a real site, and describe what you would do first if your email were taken over.

### Questions people often ask

**Is open source software less secure because anyone can read it?** Not for that reason. Reading helps defenders as well as attackers. What matters is whether someone actually reviews and repairs it.

**Is antivirus software enough?** It is one layer. It does not stop you giving a password to a fake page, and it cannot repair a program you have not updated.

**Are longer passwords still needed with two factors?** Yes. Each factor should hold on its own, since either can be lost.

**Should a beginner care about this yet?** Yes. The habits are cheapest to learn at the start. Using parameters in queries and a library for passwords takes no longer than doing it wrongly.

**Can software ever be completely secure?** No useful program can promise that. The honest goal is to make attacks costly, notice them quickly and recover well.

### A route through the topic

Begin with the three goals and the words for risk. Practise a threat model on something you use, such as a shared notes app. Then study passwords, which show how careful design turns a stolen database from a catastrophe into a nuisance. Finish with the attack patterns and check your own accounts against them. Come back to the first lesson afterwards: the three goals will read differently once you have seen for yourself how each one of them can fail.
