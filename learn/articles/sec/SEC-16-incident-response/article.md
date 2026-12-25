## The 60-second version

An **incident** is an event that harms or threatens your systems or data. Prepare roles, contacts, backups and logs beforehand. When it happens: confirm, **contain**, preserve evidence, remove the cause, restore, tell those who must know, and afterwards fix what let it happen.

![Notice it, stop it spreading, remove the cause and restore service.](img/idea.svg)

## Use this when

Something is wrong now, or you write the plan for when it is.

**Not this topic:** evidence handling in depth is in [[SEC-17]].

### Two clocks during an incident

A teacher notices missing files at 10:15 and reports them at 10:25. The last known successful access was 09:40. Which time belongs in the incident timeline?

All three belong, each with its meaning. The last successful access helps bound the uncertainty. The observation records when someone noticed a problem. The report records when the response team was informed. Keeping these events separate avoids claiming that the files disappeared at exactly the moment someone looked.

## When you're stuck on a problem like this

Ask: what do we know, what do we only suspect, what is the worst thing still possible, and what action stops it with least loss of evidence?

## Cheat card

| phase | key act |
|---|---|
| prepare | roles, contacts, backups, logs |
| detect | confirm and rate severity |
| contain | isolate, disable accounts |
| eradicate | remove cause and persistence |
| recover | restore and watch |
| learn | blameless review |
