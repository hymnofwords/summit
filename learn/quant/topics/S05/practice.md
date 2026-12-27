# Practice · 7 problems

### Warm-up

**1.** Budget 100 µs: network 40, decoding 15, strategy 20, risk 10. Rest?

<details class="answer">
<summary>Solution</summary>

**15 µs**.

</details>

**2.** 1,000 requests, each hits 20 services, of which 1% are slow. Share of slow requests?

<details class="answer">
<summary>Solution</summary>

1 − 0.99²⁰ = **18%**.

</details>

### Core

**3.** 95% of the time is in one function; you make it 10 times faster. Total?

<details class="answer">
<summary>Solution</summary>

1/(0.05 + 0.095) = **6.9 times**.

</details>

**4.** Array of structures or structure of arrays, if you only sum up prices?

<details class="answer">
<summary>Solution</summary>

**Structure of arrays**: the prices lie next to each other in the cache.

</details>

**5.** Producer 12,000/s, consumer 10,000/s, buffer 100,000. How long does it last? And then?

<details class="answer">
<summary>Solution</summary>

**50 s**; then slow down, discard or merge (only the last state per level).

</details>

**6.** Average 40 µs, 99.9% at 3 ms. What do you look for?

<details class="answer">
<summary>Solution</summary>

Pauses: garbage collection, memory allocation, change of threads, locks.

</details>

### Interview

**7.** *"You are told to halve the latency. First step?"*

<details class="answer">
<summary>Solution</summary>

**Measure**, with a distribution and by stages. Not guess, not rewrite.

</details>
