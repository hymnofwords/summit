---
id: NET-01.01
title: "Packets: how a message crosses the world"
level: L0
hard: false
prereqs: []
cues: ["how does the internet work", "what is a packet", "packet switching", "router", "latency and bandwidth", "why is my connection slow", "packet loss", "round trip time", "ping", "circuit switching versus packet switching", "hop", "best effort delivery", "throughput"]
---

> [!story] Sending a book through the post
> A woman must send a thick manuscript to a friend abroad, and the post office accepts only thin envelopes. So she cuts the manuscript into pages, writes the friend's address and a page number on each envelope, and drops them all in the box. Some go by one plane and some by another. One is lost in a sorting room. The friend lays the envelopes out in order, sees that page 57 is missing, and writes back: send 57 again. The book arrives whole, although no single lorry ever carried it.

The internet moves messages in exactly this way. Your photo, your video call and this page are not sent as one continuous stream down one reserved wire. They are chopped into small pieces called **packets**, each labelled with where it is going, and each piece is passed from machine to machine until it arrives.

This lesson explains why that design was chosen, what a router does, and what the words **latency** and **bandwidth** mean. The other lessons build the rest of the picture on top of packets.

### The picture: numbered envelopes

> [!picture] A postal system for data
> Each envelope travels on its own.
>
> | In the post | On the internet |
> |---|---|
> | a thin envelope | a **packet**, usually up to about 1500 bytes |
> | the address on the front | the **destination IP address** |
> | the return address | the source IP address |
> | a sorting office | a **router** |
> | the page number | a sequence number |
> | "please send page 57 again" | retransmission |
> | how long a letter takes | **latency** |
> | how many letters arrive per day | **bandwidth** or throughput |
>
> **Where the picture breaks.** A post office promises to try hard and usually succeeds. Internet routers will throw a packet away without telling anyone when they are busy. Reliability has to be added by the two ends.

![A message is split into three numbered packets that pass through different routers and are put back in order by the receiver.](img/packets.svg)

### Why not reserve a line?

The old telephone network worked differently. When you made a call, the exchanges set aside a path between you and the other person for as long as the call lasted. This is **circuit switching**. It gives steady quality, and it wastes the path whenever nobody is speaking.

Computers talk in bursts. You click, a lot of data arrives, and then nothing happens for a minute while you read. Holding a line open through that silence would be extravagant.

**Packet switching** shares every link among whoever has something to send at that moment. When you are quiet, others use the capacity. The price is that nothing is guaranteed: if everyone sends at once, packets wait in queues or are dropped.

> [!why] Why small pieces rather than whole files
> Imagine one link shared by a person sending a large film and a person sending a short message. If the film went as a single block, the message would wait until it finished. Cut into packets, the message's few pieces slip in between the film's pieces and arrive almost at once. Small pieces also make errors cheap: a damaged packet costs one packet, not the whole file.

#### Example: cutting up a photo

A photo of 3 000 000 bytes is sent in packets that each carry about 1460 bytes of the photo, the rest being labels. That is about 2055 packets. If one is lost, about 1460 bytes must be sent again, which is less than a tenth of one per cent of the photo.

### Routers and hops

A **router** is a machine with several connections. It reads the destination address on each arriving packet and decides which connection to send it out on. It does not know the whole route. It knows only the next step, like a signpost.

Each step from one router to the next is a **hop**. A packet from a phone in one country to a server in another may make ten to twenty hops: the home router, the provider's network, a few long-distance networks, then the network where the server lives.

This is why the internet is robust. If one link fails, routers learn of it and send later packets another way. No single part has to stay up for the whole system to work.

#### Example: following the path

The tool `traceroute` (called `tracert` on Windows) shows the hops:

```bash
traceroute example.org
```

It works by a neat trick. Every packet carries a number called **time to live**, which each router reduces by one. When it reaches zero the router discards the packet and reports back. The tool sends packets with a time to live of 1, then 2, then 3, and so collects one reply from each router along the way.

The same field protects the network: a packet caught in a loop cannot circle for ever.

### Latency and bandwidth

These are two different measures of a connection, and people often confuse them.

- **Latency** is the time for something to get from one end to the other. It is measured in milliseconds.
- **Bandwidth** is how much can pass per second. It is measured in bits per second.

A water pipe helps. Latency is how long before the first drop comes out, which depends on the length of the pipe. Bandwidth is how fast water flows once it arrives, which depends on its width.

The **round trip time** is the time for a small message to go there and a reply to come back. The tool `ping` measures it.

Latency has a floor set by physics. Light in an optical fibre covers about 200 000 kilometres a second. London to New York is about 5 600 kilometres, so one way takes at least 28 milliseconds, and a round trip at least 56. No upgrade can remove that. Real figures are higher because the cables do not run straight and every router adds a little.

#### Example: which one matters?

You download a file of 100 megabytes on a line of 80 megabits per second. First convert: 80 megabits is 10 megabytes. The download takes about 10 seconds, and latency hardly matters.

Now load a web page that needs 40 small files one after another, each a few kilobytes, with a round trip of 100 milliseconds. The data is tiny, but the waiting is 40 × 100 ms, which is 4 seconds. A wider line would not help at all. Fetching several files at once, or keeping them closer to you, would.

> [!why] Why games and calls care about latency
> A voice call needs little data, only a few thousand bytes a second. But a reply that arrives half a second late makes people talk over each other. That is why a connection can be excellent for films, which can be downloaded a little ahead, and poor for conversation.

### When the network is busy

Every router has a waiting line, a **queue**, for packets that cannot leave yet. Waiting adds delay, and the delay varies from packet to packet. This variation is called **jitter**, and it is what makes a call stutter.

When the queue is full, new packets are dropped. That sounds careless, but it is the signal the network uses to say "slow down". Well-behaved senders notice the loss and reduce their rate, and you will see how in the next lessons.

The guarantee the network offers is therefore called **best effort**: it will try. It does not promise that a packet arrives, that it arrives once, or that packets arrive in order.

### Where the delay comes from

A packet's journey time is made of four parts.

| part | cause | can it be reduced? |
|---|---|---|
| propagation | distance divided by the speed of the signal | only by moving closer |
| transmission | time to push the bits onto the link | yes, with more bandwidth |
| queueing | waiting behind other packets | yes, by less congestion |
| processing | routers reading the headers | usually tiny |

For a short message over a long distance, propagation dominates. For a large file over a slow line, transmission dominates. Knowing which one you are fighting saves a great deal of wasted effort.

### Who owns it all

No one company runs the internet. It is a network of networks: providers, companies, universities and others, each running their own routers and agreeing to pass one another's packets. What makes it one internet is that all of them follow the same open rules, called **protocols**. A protocol says what the labels on a packet mean and how each side should respond.

The rules are published as documents called RFCs, so anyone may write software that joins in. That openness is why a new kind of application can appear without asking any network operator for permission.

Large services shorten the journey by keeping copies of their pages and videos on machines in many cities, called a **content delivery network**. Your request goes to the nearest copy, which cuts the latency that distance would otherwise force on you.

### A very short history

In the 1960s researchers looked for a way to connect computers that would keep working when parts of the network failed. Packet switching answered that, and a research network called ARPANET began passing packets between universities in 1969. In the 1970s Vint Cerf, Bob Kahn and others designed common rules so that separately built networks could be joined: a network of networks. Those rules became TCP and IP.

The World Wide Web came much later, proposed by Tim Berners-Lee in 1989 as a way to link documents. It ran on top of the network that already existed, which shows the strength of the design: a new use needed no new roads.

### Common mistakes

> [!watch] Confusing bandwidth with speed of response
> A faster plan raises how much arrives per second. It does not shorten the time for the first byte to arrive from a distant server.

> [!watch] Mixing bits and bytes
> Line speeds are quoted in bits and file sizes in bytes. Divide the line speed by eight before estimating a download.

> [!watch] Thinking the path is fixed
> Two packets of the same message can take different routes and arrive in either order.

> [!watch] Believing a router guarantees delivery
> Routers drop packets when overloaded and tell nobody. Reliability is the job of the two ends.

> [!watch] Treating a lost ping as a dead machine
> Some machines and firewalls refuse to answer ping while serving web pages perfectly well.

### Check yourself

<details class="answer">
<summary>Why does packet switching suit computers better than circuit switching?</summary>

Computers send in bursts with long silences. Sharing links packet by packet lets others use the capacity during the silences.
</details>

<details class="answer">
<summary>What does a router know about a packet's route?</summary>

Only which connection to use for the next hop towards the destination address.
</details>

<details class="answer">
<summary>Roughly how long does a 50 megabyte file take on a 40 megabit per second line?</summary>

40 megabits is 5 megabytes a second, so about 10 seconds.
</details>

<details class="answer">
<summary>A page needs 30 requests in sequence with a 50 ms round trip. How long is spent waiting at least?</summary>

30 × 50 ms, which is 1.5 seconds, whatever the bandwidth.
</details>

<details class="answer">
<summary>What is jitter and who suffers from it?</summary>

Variation in delay between packets. Live calls and games suffer most.
</details>

<details class="answer">
<summary>What stops a packet looping for ever?</summary>

The time to live field, which every router reduces until the packet is discarded.
</details>

### Change one thing

In the London to New York example, move the server to a city 560 kilometres away. Predict the new minimum round trip. The distance is a tenth, so the floor falls from 56 ms to about 6 ms. Nothing else about the connection changed.

Now double the size of the file you fetch instead. The wait for the first byte stays the same, and only the time to receive the rest grows. The two measures really are independent.

That single idea, move the data closer, is behind content delivery networks, regional data centres and the cache in your own browser.
