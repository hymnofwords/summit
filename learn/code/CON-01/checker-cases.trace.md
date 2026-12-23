| Author's answer | Program printed | What changed | exact | tokens | nocase | float 1e-6 |
|---|---|---|---|---|---|---|
| `20⏎` | `20⏎` | same text | OK | OK | OK | OK |
| `20⏎` | `Enter␣n:␣Total:␣20⏎` | a friendly prompt | **wrong** | **wrong** | **wrong** | **wrong** |
| `3␣5␣8⏎` | `3␣␣5⏎8⏎` | different spacing | **wrong** | OK | OK | OK |
| `3␣5␣8⏎` | `3␣5␣8␣⏎` | a space at the end of the line | **wrong** | OK | OK | OK |
| `Case␣#1:␣3⏎⏎Case␣#2:␣12⏎` | `Case␣#1:␣3⏎⏎Case␣#2:␣12⏎⏎` | an extra blank line at the end | **wrong** | OK | OK | OK |
| `YES⏎` | `yes⏎` | lower-case answer | **wrong** | **wrong** | OK | **wrong** |
| `0.333333⏎` | `0.3333333333⏎` | more decimals | **wrong** | **wrong** | **wrong** | OK |
| `0.333333⏎` | `0.33⏎` | too few decimals | **wrong** | **wrong** | **wrong** | **wrong** |
| `1000000⏎` | `1e+06⏎` | scientific notation | **wrong** | **wrong** | **wrong** | OK |
| `2.50⏎` | `2.5⏎` | no trailing zero | **wrong** | **wrong** | **wrong** | OK |

`␣` marks a space and `⏎` a line break.
