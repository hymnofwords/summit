## The 60-second version

Everything from the browser can be changed by the sender. Check **permission** on every request, keep data and code apart (**parameterised queries**, **output encoding**), protect sessions and keep components updated. The **OWASP Top 10** lists the commonest failures.

![Input crosses a trust boundary, is checked, used carefully and encoded on the way out.](img/idea.svg)

## Use this when

You write or review a site or an API.

**Not this topic:** passwords are in [[KEY-06]] and TLS in [[KEY-04]]. Test only your own applications or ones you have written permission for.

### Who decides whether a button works?

A school portal hides the edit button from students. A teacher asks whether the grade records are now protected. Which part of the application actually saves a change?

The server writes the record, so it needs to check the signed-in user, the requested action and the specific class before saving. The page can hide irrelevant buttons to make the interface clearer. A server-side test should also confirm that a student role receives a refusal and the mark stays unchanged.

## When you're stuck on a problem like this

For each input, ask where it ends up: a query, a page, a file path, a command, a web address. Each destination has its own safe method.

## Cheat card

| flaw | defence |
|---|---|
| broken access control | check ownership on the server |
| injection | parameters, not string joining |
| XSS | encode output, content security policy |
| CSRF | SameSite cookies and tokens |
