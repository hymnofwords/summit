Turning FLOUR into FLOWER. Cell (i, j) is the fewest edits to turn the first i letters of the first word into the first j letters of the second.

| |  | F | L | O | W | E | R | 
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| (empty) | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 
| F | 1 | 0 | 1 | 2 | 3 | 4 | 5 | 
| L | 2 | 1 | 0 | 1 | 2 | 3 | 4 | 
| O | 3 | 2 | 1 | 0 | 1 | 2 | 3 | 
| U | 4 | 3 | 2 | 1 | 1 | 2 | 3 | 
| R | 5 | 4 | 3 | 2 | 2 | 2 | 2 | 

The answer is 2, in the bottom-right cell: replace U by W, then insert E.
