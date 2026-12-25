---
id: SEC-07.03
title: "Cross-site scripting and browser rules"
level: L4
hard: false
prereqs: [SEC-07.02]
cues: ["XSS", "same origin policy", "CSRF", "content security policy", "SameSite cookie"]
---

The **same-origin policy** stops one site reading another's data. **XSS** breaks it: your site shows someone's input as script, which then runs with your visitors' rights. **Encode** on output (frameworks do this; beware raw-HTML escapes), and add a **Content Security Policy**. **CSRF** makes a visitor's browser send a request to your site using their cookie; defend with `SameSite` cookies and anti-forgery tokens.

#### Example: encoding for HTML

```python
import html
comment = '<script>steal()</script>'
print('<p>' + comment + '</p>')
print('<p>' + html.escape(comment) + '</p>')
```

```output
<p><script>steal()</script></p>
<p>&lt;script&gt;steal()&lt;/script&gt;</p>
```

The second shows the text instead of running it.

> [!watch] One encoding for every place
> HTML, attributes, addresses and script each differ.

### Check yourself

<details class="answer">
<summary>What does XSS let an attacker do?</summary>

Act as the victim within your site.
</details>

<details class="answer">
<summary>Which cookie setting limits CSRF?</summary>

SameSite.
</details>
