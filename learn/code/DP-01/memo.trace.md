Plain recursion, who(n) = who(n-1) + 2 * who(n-2): every call is listed.

who(5)
  who(4)
    who(3)
      who(2)
        who(1)
        who(0)
      who(1)
    who(2)
      who(1)
      who(0)
  who(3)
    who(2)
      who(1)
      who(0)
    who(1)

Result 21 after 15 calls.

With a table of remembered answers:

who(5) computing
  who(4) computing
    who(3) computing
      who(2) computing
        who(1) = 1 (base case)
        who(0) = 1 (base case)
      who(2) = 3 (stored)
      who(1) = 1 (base case)
    who(3) = 5 (stored)
    who(2) = 3 (looked up)
  who(4) = 11 (stored)
  who(3) = 5 (looked up)
who(5) = 21 (stored)

Result 21; the body ran 4 times (once for each of n = 2, 3, 4, 5).
