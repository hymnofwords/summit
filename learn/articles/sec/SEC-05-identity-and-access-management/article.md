## The 60-second version

**Authentication** asks who you are. **Authorisation** asks what you may do. **IAM** manages both across a life: accounts are created, changed and removed. Give the **least privilege** that does the job, use several factors, and review who has what.

![The system checks who you are, then what you may do, and records it.](img/idea.svg)

## Use this when

You design logins and permissions, or clean up accounts in an organisation.

**Not this topic:** passwords and passkeys in detail are in [[KEY-06]].

### A valid login and a closed door

A student signs in successfully and can read her own marks. She also helps run the class website. Should that role let her edit grades?

Signing in establishes which account is making the request. Authorisation checks whether that account may perform this action on this record. Website editor and grade editor are different responsibilities. Try writing the decision as a sentence with a person, a verb and an object. Missing any one can make the rule too broad.

## When you're stuck on a problem like this

Name the subject, the action and the object. Then find the rule that allows it and who approved that rule. If no rule exists, the answer is no.

## Cheat card

| idea | meaning |
|---|---|
| factors | know, have, are |
| RBAC | rights come from roles |
| ABAC | rights come from attributes |
| PAM | extra care for powerful accounts |
