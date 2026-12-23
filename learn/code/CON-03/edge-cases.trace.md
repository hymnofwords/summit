| case | right answer | zero start | duplicates | sort index | sentinel |
|---|---|---|---|---|---|
| sample 3 1 4 1 5 | 4 | ok | ok | ok | ok |
| one number | none | ok | ok | **crash** | ok |
| two equal numbers | none | ok | **5** | **crash** | ok |
| all negative | -2 | **none** | ok | ok | ok |
| repeated maximum | 8 | ok | **9** | ok | ok |
| two numbers | 1 | ok | ok | ok | ok |
| zeros | 0 | **none** | ok | ok | ok |
| smallest int | -2147483648 | **none** | **none** | ok | **none** |

Cases that caught each bug: zero start 3, duplicates 3, sort index 2, sentinel 1.
