## The 60-second version

Flaws are cheapest to fix early. Model threats at design, review code, check the libraries you pull in, automate tests in the pipeline, keep secrets out of the code and watch what runs. Your software includes **everything it depends on**.

![Each stage of building has its own check.](img/idea.svg)

## Use this when

You plan a project, set up a build pipeline, or deploy to containers, cloud or phones.

**Not this topic:** web flaws are in [[SEC-07]].

### A test that follows the rule

A library app lets members renew their own loans. A developer tests one successful renewal. Which second example would tell you whether the word own has actually been implemented?

Create two fictional members in a test fixture. Confirm that each can renew their own loan and that the application refuses a renewal for the other member. Check that the due date stays unchanged after refusal. Keeping both cases together helps future maintainers see the exact boundary the feature promises.

## When you're stuck on a problem like this

Ask at which stage this could have been caught, and add the check there. If no stage could have caught it, ask what would have limited the damage once it ran.

## Cheat card

| stage | check |
|---|---|
| design | threat model, abuse cases |
| code | review, static analysis |
| dependencies | inventory, updates |
| deploy | least privilege, no secrets in images |
