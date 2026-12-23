// Short pieces quoted in ADH-02. Each region compiles and is checked by the asserts in main.
#include <bits/stdc++.h>
using namespace std;

// [region sample-first]
// Turn the sample of the statement into asserts before writing anything else.
int fineOf(int lateDays, int price, bool member) {
    int tierA = min(max(lateDays - 3, 0), 7), tierB = max(lateDays - 10, 0);
    int owed = min(2 * tierA + 5 * tierB, price);
    return member ? owed / 2 : owed;
}
void checkSamples() {
    assert(fineOf(12, 20, true) == 10);      // the sample of the statement
    assert(fineOf(3, 20, false) == 0);       // the last free day
    assert(fineOf(4, 20, false) == 2);       // the first paid day
}
// [endregion]

// [region read-input]
// The usual reading pattern: a count, then that many records.
struct Loan { int price, lateDays; bool member; };
vector<Loan> readLoans(istream& in) {
    int n;
    in >> n;
    vector<Loan> loans(n);
    for (Loan& loan : loans) {
        int m;
        in >> loan.price >> loan.lateDays >> m;
        loan.member = (m == 1);
    }
    return loans;
}
// [endregion]

// [region rule-flags]
// A counter is an int that remembers a number. A flag is a bool that remembers one fact.
struct Account {
    int failedInRow = 0;     // counter: wrong passwords in a row
    bool locked = false;     // flag: once set, it stays set
    void attempt(bool correct, int allowed) {
        if (locked) return;                                   // a locked account ignores everything
        failedInRow = correct ? 0 : failedInRow + 1;          // a right password resets the counter
        if (failedInRow >= allowed) locked = true;
    }
};
// [endregion]

// [region quote-flag]
// A flag that flips back and forth: are we inside quotation marks right now?
int digitsOutsideQuotes(const string& text) {
    bool inQuotes = false;
    int count = 0;
    for (char c : text) {
        if (c == '"') inQuotes = !inQuotes;                   // each quote mark toggles the flag
        else if (!inQuotes && isdigit((unsigned char)c)) ++count;
    }
    return count;
}
// [endregion]

// [region direction-table]
// Four directions in a table: turning is arithmetic on the index.
const int DR[4] = {-1, 0, 1, 0};
const int DC[4] = {0, 1, 0, -1};
int turnRight(int d) { return (d + 1) % 4; }
int turnLeft(int d) { return (d + 3) % 4; }
// [endregion]

// [region named-constants]
// Names carry the meaning that a bare number hides.
const int FREE_DAYS = 3;
const int CHEAP_DAYS = 7;
const int CHEAP_RATE = 2, DEAR_RATE = 5;
int tierFine(int late) {
    int cheap = min(max(late - FREE_DAYS, 0), CHEAP_DAYS);
    int dear = max(late - FREE_DAYS - CHEAP_DAYS, 0);
    return CHEAP_RATE * cheap + DEAR_RATE * dear;
}
// [endregion]

// [region tier-chain]
// The same fine as an if chain: test the largest threshold first, so the first match is the right one.
int fineChain(int late) {
    if (late > 10) return 14 + 5 * (late - 10);   // 7 days at 2 coins, then 5 coins a day
    if (late > 3) return 2 * (late - 3);
    return 0;
}
// [endregion]

// [region every-kth]
// "Every third ticket is free", with tickets numbered from 1 in the order of purchase.
int ticketPrice(int number, int price) { return number % 3 == 0 ? 0 : price; }
int ticketsTotal(int count, int price) {
    int sum = 0;
    for (int number = 1; number <= count; ++number) sum += ticketPrice(number, price);
    return sum;
}
// [endregion]

// [region skeleton]
// A starting skeleton: one function per test case, 64-bit totals, input and output passed in.
using ll = long long;
ll solveCase(istream& in) {
    int n;
    in >> n;
    ll total = 0;
    for (int i = 0; i < n; ++i) {
        ll x;
        in >> x;
        total += x;
    }
    return total;
}
void runAll(istream& in, ostream& out) {
    int cases = 1;                       // read it from the input when the statement has t test cases
    while (cases--) out << solveCase(in) << "\n";
}
// [endregion]

int main() {
    checkSamples();
    istringstream in("2\n20 12 1\n30 2 0\n");
    auto loans = readLoans(in);
    assert(loans.size() == 2 && loans[0].member && !loans[1].member && loans[1].lateDays == 2);
    Account acc;
    for (bool ok : {false, false, true, false, false, false, true}) acc.attempt(ok, 3);
    assert(acc.locked && acc.failedInRow == 3);
    assert(digitsOutsideQuotes("a1 \"b22\" c3") == 2 && digitsOutsideQuotes("\"12\"") == 0);
    assert(turnRight(3) == 0 && turnLeft(0) == 3 && turnLeft(turnRight(2)) == 2);
    for (int late = 0; late < 40; ++late) assert(tierFine(late) == 2 * min(max(late - 3, 0), 7) + 5 * max(late - 10, 0));
    for (int late = 0; late < 60; ++late) assert(fineChain(late) == tierFine(late));
    assert(ticketsTotal(7, 10) == 50 && ticketsTotal(2, 10) == 20 && ticketPrice(3, 10) == 0);
    istringstream skeletonIn("3\n1 2 3000000000\n");
    ostringstream skeletonOut;
    runAll(skeletonIn, skeletonOut);
    assert(skeletonOut.str() == "3000000003\n");
    cout << "snippets ok\n";
}
