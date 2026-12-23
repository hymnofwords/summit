```output
largest long long:          9223372036854775807 (19 digits)
largest unsigned long long: 18446744073709551615 (20 digits)
largest __int128:           170141183460469231731687303715884105727 (39 digits)

10^18 * 10^18 in 64 bits (wraps round):  12919594847110692864
10^18 * 10^18 in __int128:               1000000000000000000000000000000000000

x * y mod m with m = 999999999999999989
  64-bit product, then mod:  864474757152636950
  __int128 product, then mod: 977999999999989132
```

Exit code: 0
