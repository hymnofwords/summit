---
id: NET-01.04
title: "What happens when you open a web page"
level: L1
hard: false
prereqs: [NET-01.03]
cues: ["what happens when you type a URL", "HTTP request and response", "HTTPS", "TLS handshake", "TCP three way handshake", "SYN ACK", "status code 404", "status code 500", "certificate", "cookie", "caching in the browser", "URL parts", "GET and POST"]
---

> [!story] Ordering from a new shop by telephone
> You want to order from a shop you have never used. First you find its number in a directory. You ring, and before saying anything important you both check that you can hear each other. Then, because you are about to read out a card number, you want to be sure it is really the shop and that nobody is listening in. Only then do you say what you want. The shop answers: here it is, or we do not stock that, or something has gone wrong at our end.

Typing an address into a browser and pressing Enter sets off exactly that sequence, usually in under a second. This lesson follows it from beginning to end. It uses everything from the earlier lessons, and adds the three protocols you will meet most often: **HTTP**, **TLS** and the **TCP handshake**.

### The picture: the telephone order

> [!picture] Find, connect, verify, ask
> Four stages before you see anything.
>
> | On the telephone | In the browser |
> |---|---|
> | looking up the number | **DNS** lookup |
> | "can you hear me?" both ways | the **TCP handshake** |
> | checking who it is, and speaking privately | the **TLS handshake** |
> | stating your order | the **HTTP request** |
> | the answer | the **HTTP response** with a status code |
> | keeping the line open for a second item | reusing the connection |
>
> **Where the picture breaks.** You hang up a telephone once. A browser often holds several conversations with several servers at the same time to build one page.

![A timeline: TCP handshake of three messages, then the TLS handshake, then the encrypted request and response.](img/handshake.svg)

### Step 0: reading the address

A web address, a **URL**, has parts. It begins with a **scheme** such as `https`, then a colon and two slashes, and then the rest:

```text
shop.example.org:443/books?sort=price#reviews
```

| part | value here | meaning |
|---|---|---|
| scheme | `https` | which protocol to use |
| host | `shop.example.org` | which machine, by name |
| port | `443` | which program; usually omitted |
| path | `/books` | which thing on the server |
| query | `sort=price` | extra details for the request |
| fragment | `reviews` | a place within the page; never sent to the server |

### Step 1: the name

The browser checks its own cache, then asks the operating system, which asks a resolver. The answer is an address such as `203.0.113.7`.

### Step 2: the TCP handshake

The browser and server open a connection with three messages.

1. **SYN**: the client asks to connect and states its starting sequence number.
2. **SYN-ACK**: the server agrees, acknowledges that number and states its own.
3. **ACK**: the client acknowledges the server's number.

After these, both sides know that messages can travel in both directions.

> [!why] Why three messages and not two
> Each side must learn that the other can hear it. After two messages the client knows that, but the server does not yet know whether its reply arrived. The third message tells it. It also protects against an old, delayed SYN being mistaken for a new request: the client would not confirm it.

### Step 3: the TLS handshake

For an `https` address the two sides now set up encryption with **TLS**, Transport Layer Security. It gives three things:

- **privacy**: others on the path cannot read the data;
- **integrity**: they cannot change it unnoticed;
- **authentication**: you are talking to the holder of that name.

The server presents a **certificate**: a signed statement that a particular public key belongs to a particular domain name. Your browser trusts a list of certificate authorities, and accepts the certificate only if one of them vouches for it, the name matches and the dates are valid. The two sides then agree on a secret key using a method that a listener cannot reproduce, and use that key for the rest of the conversation. How that trick works belongs to the cryptography topics.

In the current version, TLS 1.3, this takes one round trip.

A listener can still see which addresses you contact, how much data moves and often the host name. It cannot see the path, the content or your password.

### Step 4: the request

The browser sends an HTTP request: a **method**, a path, and headers that describe the client.

```text
GET /books?sort=price HTTP/1.1
Host: shop.example.org
Accept: text/html
Cookie: session=8f3a
```

| method | intention |
|---|---|
| GET | fetch something; should change nothing |
| POST | submit data, often creating something |
| PUT | replace something |
| DELETE | remove something |

### Step 5: the response

The server replies with a **status code**, headers and usually a body.

| code | meaning |
|---|---|
| 200 | OK, here it is |
| 301 | moved permanently; go to this other address |
| 304 | not modified; use the copy you have |
| 401 | you must say who you are |
| 403 | I know who you are, and the answer is no |
| 404 | no such thing here |
| 500 | the server's own program failed |
| 503 | temporarily unable to serve |

The first digit gives the family. 2 means success, 3 go elsewhere, 4 your request was at fault and 5 the server was at fault.

### Step 6: building the page

The first response is usually an HTML document. As the browser reads it, it finds references to style sheets, scripts, images and fonts, and requests those too. It can reuse the open connection, and newer versions of HTTP send many requests over one connection at once.

It then lays out the page and paints it, often starting before everything has arrived.

#### Example: counting the waiting

Suppose a round trip takes 80 ms and nothing is cached.

| stage | round trips | time |
|---|--:|--:|
| DNS lookup | 1 | 80 ms |
| TCP handshake | 1 | 80 ms |
| TLS 1.3 handshake | 1 | 80 ms |
| request and first response | 1 | 80 ms |

That is 320 ms before the first byte of the page, not counting the server's own work. On a second visit, a cached name and an already open connection can reduce it to a single round trip.

### Caching

The server can say how long a response stays valid:

```text
Cache-Control: max-age=86400
```

For the next day the browser uses its own copy without asking. After that it can ask "has this changed?", and a `304` answer saves downloading it again.

#### Example: the update nobody sees

A site changes its style sheet but keeps the same file name, having told browsers to keep it for a year. Returning visitors see the old design. The usual fix is to put a version or a fingerprint in the name, such as `style.3f9a.css`. A new name is a new thing to the cache.

### Cookies and state

HTTP itself remembers nothing: each request stands alone. A **cookie** is a small piece of text the server asks the browser to store and send back with later requests. It usually holds a session identifier, which the server uses to remember that you are logged in.

Because a session cookie stands in for your password, it should be sent only over HTTPS and hidden from scripts where possible. Web security topics take this further.

### When it goes wrong

The message you see tells you which stage failed.

| what you see | stage that failed |
|---|---|
| "server not found" | DNS |
| "connection timed out" | no answer to the SYN |
| "connection refused" | machine reached, nothing listening |
| certificate warning | TLS: wrong name, expired or untrusted |
| 404 | HTTP: connected fine, wrong path |
| 500 or 503 | the server's program |

Reading the error as a stage number saves a great deal of guessing.

### Headers worth knowing

Headers carry the facts about a message. A few appear everywhere.

| header | sent by | meaning |
|---|---|---|
| `Host` | client | which site is wanted, since one address can serve many |
| `User-Agent` | client | what software is asking |
| `Content-Type` | either | what kind of data the body is |
| `Content-Length` | either | how many bytes the body has |
| `Set-Cookie` | server | store this and send it back |
| `Location` | server | where to go instead, with a 301 or 302 |

The `Host` header explains how thousands of small sites can share one server and one address. The server reads the name and chooses which site to answer with.

### Versions of HTTP

The first widely used version opened a new connection for every file, paying for a handshake each time. **HTTP/1.1** kept the connection open, but answered requests one after another. **HTTP/2** sends many requests at once over one connection, in small interleaved pieces. **HTTP/3** replaces TCP with QUIC, so that one lost packet stalls only the file it belongs to. The methods, status codes and headers stayed the same throughout, so a programmer's view has barely changed while the plumbing was rebuilt.

#### Example: talking to an interface, not a page

Programs use HTTP too. A weather application might send `GET /forecast?city=Pune` and receive a short block of JSON text, a list of names and values, instead of a page.

```text
HTTP/1.1 200 OK
Content-Type: application/json

{"city": "Pune", "high": 31, "low": 19}
```

An interface like this is called a web **API**. It uses the same handshake, methods and status codes as a page. Only the reader differs: a program in place of a person. That is why learning HTTP once pays off in web pages, mobile applications and services that talk to one another.

### Watching a real exchange

Your browser can show all of this. Open its developer tools, choose the network panel and reload a page. Each line is one request, with its status, size and a timing bar divided into the name lookup, connection, secure handshake, waiting and download. A single glance usually shows whether a slow page is waiting on one sluggish request or suffering from two hundred small ones.

### Redirects and the first visit

Many sites answer a request for the unencrypted address with a `301` pointing at the `https` one. The browser then starts again: a new connection, a new handshake. That costs extra round trips on the first visit, and the first request travels unprotected. Sites can send a header telling browsers to use only the secure address from then on, after which the browser makes the change itself before sending anything.

#### Example: following a redirect by hand

```bash
curl -v example.org
```

The option `-v` prints the conversation. Lines starting with `>` are what was sent and lines starting with `<` are what came back. You will see the name being resolved, the connection opening, the request headers and the status line. If the answer is a redirect, the `Location` header says where to go next, and `-L` tells the tool to follow it.

### What the server does in between

Between receiving your request and replying, the server's program has its own work. It may check who you are from the cookie, read from a database, combine the data with a page template and compress the result. Compression often shrinks text to a quarter of its size, which saves far more time than it costs.

When a page is slow, the browser's timing bar separates this **waiting** time from the download. Long waiting points at the server's program or its database. A long download points at size or bandwidth. A long connection stage points at distance. The three call for completely different fixes, so look before changing anything.

### Common mistakes

> [!watch] Thinking HTTPS means the site is honest
> It proves you reached the holder of that name privately. A dishonest site can have a valid certificate for its own name.

> [!watch] Ignoring certificate warnings
> The warning means the privacy and identity guarantees are missing. Passwords typed past it may be read by someone else.

> [!watch] Using GET to change data
> Links are fetched by previews, crawlers and caches. A GET that deletes something will eventually delete it by accident.

> [!watch] Putting secrets in the query string
> Addresses are recorded in histories and server logs. Send secrets in the body or a header.

> [!watch] Blaming the network for a 500
> The network delivered both messages. The fault is in the server's own code.

### Check yourself

<details class="answer">
<summary>Put in order: TLS, DNS, HTTP, TCP.</summary>

DNS, then TCP, then TLS, then HTTP.
</details>

<details class="answer">
<summary>Is the fragment after # sent to the server?</summary>

No. The browser uses it only to move within the page.
</details>

<details class="answer">
<summary>What is the difference between 401 and 403?</summary>

401 asks you to prove who you are. 403 refuses even though it knows.
</details>

<details class="answer">
<summary>What does a 304 response save?</summary>

The download of the body, since the browser's stored copy is still current.
</details>

<details class="answer">
<summary>Can someone on the same Wi-Fi read the password you send over HTTPS?</summary>

No. They can see that you are talking to a server, and roughly how much, but not the content.
</details>

<details class="answer">
<summary>You get "connection refused". Did the name lookup work?</summary>

Yes. You have an address and reached the machine, which answered that nothing is listening on that port.
</details>

### Change one thing

In the table of round trips, move the server so that a round trip takes 10 ms instead of 80. Predict the time to the first byte. Four round trips now cost 40 ms. The protocols did not change at all, and neither did a line of the server's code or of the page itself.

Then keep 80 ms but assume the connection is already open and the name cached. One round trip remains. Good web performance work is mostly one of these two moves: shorten each trip, or make fewer of them. Measure first, so that you know which of the two your page needs.
