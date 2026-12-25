# Lab · Convert old fills without moving the money

**Version 1** of a fill stores the price and the fee in steps of 0.01. **Version 2** uses steps of 0.0001 and adds the currency of the fee. All old fees were in US dollars. Version 2 also allows a part called notes, which never changes money. Any other unknown field is not allowed.

| # | Version | Fill ID | Instrument | Side | Shares | Price in steps | Fee in steps | Other fields |
|---|---|---|---|---|---|---|---|---|
| A | 1 | 9007199254740992 | INS-7 | sell | 100 | 4,130 | 50 | |
| B | 1 | 9007199254740993 | INS-7 | buy | 300 | 4,125 | 150 | |
| C | 1 | 9007199254740995 | INS-9 | buy | 40 | 1,999 | 20 | |
| D | 2 | 9007199254740997 | INS-9 | sell | 10 | 200,550 | 500 | currency USD, notes: paper desk |
| E | 1 | 9007199254740999 | INS-7 | buy | 200 | 4,127 | 100 | rebate in steps: 25 |
| F | 1 | 9007199254741001 | INS-9 | buy | 60 | 20.01 | 30 | |

### Part 1: IDs

1. A program reads the IDs of A, B and C as ordinary numbers. They become 9007199254740992, 9007199254740992 and 9007199254740996. How many different fills does it think there are? Name one thing that goes wrong next.
2. How should the ID be written in the file?

### Part 2: convert

3. Decide for each of the six records: convert, leave as it is, or set aside. Give the reason for each one you set aside.
4. Write the version 2 price and fee for every record you accept.
5. Show that number of records, shares and money (shares × price) are the same before and after.
6. **Break it.** Run your conversion of B a second time without looking at the version. What price does it show?
7. If a careless program skipped the unknown field in E, by how much money would it be wrong?

### Part 3: your own contract

8. Write the fields of an instrument record and of a quote record. Mark which are text and which are whole numbers. For each record, give one bad example that your reader must refuse.
9. You will ask three things: "show fill B", "average price of INS-7 over ten years" and "what did the broker send, in order?". Choose a way of storing for each, with one reason.

**Hand in:** the decision for each record, the totals before and after, and one bad example for each of your two new records. If you write a program, it must give the same result when it reads its own output.
