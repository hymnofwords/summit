// Snippets for ADH-05. Each region is shown in an article section; main checks every one with the pretend judge.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;

// [region flush-variants]
// Four ways to send one query so that the judge really receives it. Each of them flushes.
void askWithEndl(ostream& out, int x) { out << "? " << x << endl; }                  // newline, then flush
void askWithFlush(ostream& out, int x) { out << "? " << x << "\n" << flush; }        // the same, written out
void askWithCall(ostream& out, int x) { out << "? " << x << "\n"; out.flush(); }
void askWithPrintf(int x) { printf("? %d\n", x); fflush(stdout); }                   // the C way
// [endregion]

// [region fast-io-main]
// The usual fast-input preamble breaks the automatic flush: cin.tie(nullptr) cuts the link between cin and cout.
// An interactive program must either leave the preamble out or flush by hand after every question.
void solve(istream& in, ostream& out);
int mainWithFastIo() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);                                        // from now on reading does NOT flush cout
    solve(cin, cout);                                        // so every "? ..." inside solve must end with endl or flush
    return 0;
}
// [endregion]

// [region read-reply]
// A reply of -1 usually means "your last line was wrong, stop now". Exit at once; a loop that goes on gets "Wrong answer".
bool readReply(istream& in, long long& reply) {
    if (!(in >> reply)) return false;                        // the judge closed the conversation
    return reply != -1;
}
// [endregion]

// [region counted-ask]
// A small wrapper that keeps count, so a mistake in the strategy shows up on your machine and not on the judge.
struct Asker {
    istream& in;
    ostream& out;
    int limit;
    int used = 0;
    string ask(const string& question) {
        ++used;
        assert(used <= limit && "more questions than the statement allows");
        out << "? " << question << endl;
        string reply;
        in >> reply;
        return reply;
    }
};
// [endregion]

// [region queries-needed]
// The fewest questions that can ever be enough: each question has at most k different replies, so after q questions
// there are at most k^q different conversations. All n possible answers need different conversations: k^q >= n.
int queriesNeeded(long long n, int k) {
    int q = 0;
    __int128 reach = 1;                                      // k^q, kept in 128 bits so that n near 10^18 cannot overflow
    while (reach < n) { reach *= k; ++q; }
    return q;
}
// [endregion]

// [region first-true]
// Binary search over places 1..n for the first place where a yes-or-no question answers yes (n + 1 if never).
// The question must go from no to yes once and stay yes: that is what makes halving legal.
template <class Question>
int firstYes(int n, Question isYes) {
    int lo = 1, hi = n + 1;                                  // the answer is in lo..hi
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;                        // written this way so that lo + hi can never overflow
        if (isYes(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
// [endregion]

// [region unknown-bound]
// When the upper limit is unknown, double until the answer is passed, then halve inside the last doubling.
// isYes(x) is "the secret is at most x": no for small x and yes for large x.
template <class Question>
long long secretAtMost(Question isYes) {
    long long hi = 1;
    while (!isYes(hi)) hi *= 2;                              // 1, 2, 4, 8, ...: about log2(secret) questions
    long long lo = hi / 2 + 1;                               // the secret is above the last "no" (and at least 1)
    while (lo < hi) {                                        // then about log2(secret) more
        long long mid = lo + (hi - lo) / 2;
        if (isYes(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
// [endregion]

// [region candidates-left]
// What an adaptive judge may do: change its secret as long as it stays consistent with every reply so far.
// Keep the interval of values that are still possible; a reply that empties it means the judge cheated.
struct Candidates {
    long long lo, hi;                                        // the secret x satisfies lo <= x <= hi
    void reply(long long guess, char verdict) {              // '<': x < guess, '>': x > guess, '=': x == guess
        if (verdict == '<') hi = min(hi, guess - 1);
        else if (verdict == '>') lo = max(lo, guess + 1);
        else lo = hi = guess;
    }
    long long count() const { return hi >= lo ? hi - lo + 1 : 0; }
};
// [endregion]

void solve(istream& in, ostream& out) {                      // a stand-in so that fast-io-main compiles: echo one reply
    int x;
    in >> x;
    out << x << endl;
}

int main() {
    // flush-variants: the pretend judge sees every line
    {
        LocalJudge judge([](const string& line) -> vector<string> { return {line}; });
        judge.tie(false);
        askWithEndl(judge.out, 1);
        askWithFlush(judge.out, 2);
        askWithCall(judge.out, 3);
        assert(judge.lines == 3 && judge.transcript.size() == 6);
        string echo;
        getline(judge.in, echo);
        assert(echo == "? 1");
    }
    // no flush and no tie: the reply never arrives
    {
        LocalJudge judge([](const string& line) -> vector<string> { return {line}; });
        judge.tie(false);
        judge.out << "? 9\n";
        string reply;
        judge.in >> reply;
        assert(judge.starved && judge.lines == 0);
    }
    // read-reply
    {
        istringstream ok("5"), minusOne("-1"), closed("");
        long long r;
        assert(readReply(ok, r) && r == 5);
        assert(!readReply(minusOne, r));
        assert(!readReply(closed, r));
    }
    // counted-ask: three questions, then the fourth would trip the limit
    {
        LocalJudge judge([](const string&) -> vector<string> { return {"yes"}; });
        Asker asker{judge.in, judge.out, 3};
        for (int i = 0; i < 3; ++i) assert(asker.ask(to_string(i)) == "yes");
        assert(asker.used == 3);
    }
    // queries-needed
    assert(queriesNeeded(1, 2) == 0 && queriesNeeded(2, 2) == 1 && queriesNeeded(3, 2) == 2 && queriesNeeded(1000, 2) == 10);
    assert(queriesNeeded(1000, 3) == 7 && queriesNeeded(9, 3) == 2 && queriesNeeded(10, 3) == 3);
    assert(queriesNeeded(1000000000000000000LL, 2) == 60 && queriesNeeded(1000000000000000000LL, 10) == 18);
    // first-true
    for (int n = 1; n <= 40; ++n)
        for (int p = 1; p <= n + 1; ++p) {
            int asked = 0;
            int got = firstYes(n, [&](int i) { ++asked; return i >= p; });
            assert(got == p && asked <= queriesNeeded(n + 1, 2));
        }
    // unknown-bound
    for (long long secret = 1; secret <= 3000; ++secret) {
        int asked = 0;
        long long got = secretAtMost([&](long long x) { ++asked; return secret <= x; });
        assert(got == secret);
        int bits = queriesNeeded(secret, 2);
        assert(asked <= 2 * bits + 2);
    }
    // candidates-left
    {
        Candidates c{1, 100};
        c.reply(50, '<');
        assert(c.count() == 49);
        c.reply(25, '>');
        assert(c.lo == 26 && c.hi == 49 && c.count() == 24);
        c.reply(30, '=');
        assert(c.count() == 1);
        c.reply(40, '<');
        assert(c.count() == 1);
        c.reply(10, '>');
        assert(c.count() == 1);
        c.reply(20, '<');
        assert(c.count() == 0);
    }
    puts("snippets ok");
}
