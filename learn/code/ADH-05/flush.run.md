```output
| how the line is sent | reply arrives | lines the judge saw | flushes |
|---|---|---:|---:|
| `out << "? 5" << endl` | yes | 1 | 1 |
| `out << "? 5\n" << flush` | yes | 1 | 1 |
| `out << "? 5\n"; out.flush();` | yes | 1 | 1 |
| `out << unitbuf` once, then `out << "? 5\n"` | yes | 1 | 1 |
| `out << "? 5\n"` and cin tied to cout (the default) | yes | 1 | 1 |
| `out << "? 5\n"` after `cin.tie(nullptr)` | **no: the program waits for ever** | 0 | 0 |
| `out << "? 5" << flush` (no newline) | **no: the program waits for ever** | 0 | 1 |

A line is delivered only when it has been flushed and ends with a newline. Reading from cin flushes cout by itself only while the two are tied, which is the default and is switched off by the common fast-input preamble.
```

Exit code: 0
