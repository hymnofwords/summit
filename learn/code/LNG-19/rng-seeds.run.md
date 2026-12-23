```output
two generators with seed 12345 agree on the first 5 numbers: yes
a generator with seed 54321 gives the same first number as seed 12345: no
first three numbers of seed 12345: 346 521 285 (each taken mod 1000)

RAND_MAX on this compiler: 32767
g() % (3 * 2^30), 32-bit generator, 300000 draws, seed 7
  share of results below 2^30: 0.501  (a fair draw gives 0.333)
  with uniform_int_distribution: 0.334
```

Exit code: 0
