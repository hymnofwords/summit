**Step 1.** Covered so far: nothing

| column | sets that could still cover it | count |
|---:|---|---:|
| 1 | A{1,2}, D{1,3} | 2 |
| 2 | A{1,2}, E{2,4,5}, G{2} | 3 |
| 3 | B{3,4}, D{1,3} | 2 |
| 4 | B{3,4}, E{2,4,5}, F{4,5} | 3 |
| 5 | C{5}, E{2,4,5}, F{4,5} | 3 |

Branch on column 1 (only 2 choices). Take A{1,2}.

**Step 2.** Covered so far: {1,2}

| column | sets that could still cover it | count |
|---:|---|---:|
| 3 | B{3,4} | 1 |
| 4 | B{3,4}, F{4,5} | 2 |
| 5 | C{5}, F{4,5} | 2 |

Branch on column 3 (only 1 choice). Take B{3,4}.

**Step 3.** Covered so far: {1,2,3,4}

| column | sets that could still cover it | count |
|---:|---|---:|
| 5 | C{5} | 1 |

Branch on column 5 (only 1 choice). Take C{5}.

