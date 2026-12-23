// The shell game of ADH-02.05: move the cups for real, move a start marker instead, or follow one cup.
#include <bits/stdc++.h>
using namespace std;

struct Op { char kind; long long a, b; };   // 'S' swap positions a and b (1-based), 'R' rotate left by a

// [region naive-cups]
// Move every cup for real: one rotate costs about n steps.
vector<int> naiveCups(int n, const vector<Op>& ops) {
    vector<int> row(n);
    iota(row.begin(), row.end(), 1);                       // cup i starts at position i
    for (const Op& op : ops) {
        if (op.kind == 'S') swap(row[op.a - 1], row[op.b - 1]);
        else rotate(row.begin(), row.begin() + op.a % n, row.end());   // first a cups go to the back
    }
    return row;
}
// [endregion]

// [region offset-cups]
// Keep the cups still and remember where the row starts: a rotate costs one step.
vector<int> offsetCups(int n, const vector<Op>& ops) {
    vector<int> cup(n);
    iota(cup.begin(), cup.end(), 1);
    long long start = 0;                                   // storage index of position 1
    for (const Op& op : ops) {
        if (op.kind == 'S') swap(cup[(start + op.a - 1) % n], cup[(start + op.b - 1) % n]);
        else start = (start + op.a) % n;
    }
    vector<int> row(n);
    for (int i = 0; i < n; ++i) row[i] = cup[(start + i) % n];
    return row;
}
// [endregion]

// [region track-one]
// Only one cup matters: follow its position and ignore the rest.
int whereIs(int n, const vector<Op>& ops, int cupNumber) {
    long long pos = cupNumber - 1;                         // 0-based position of the cup
    for (const Op& op : ops) {
        if (op.kind == 'S') {
            if (pos == op.a - 1) pos = op.b - 1;
            else if (pos == op.b - 1) pos = op.a - 1;
        } else {
            pos = ((pos - op.a) % n + n) % n;              // everything moves left by a, wrapping round
        }
    }
    return int(pos) + 1;
}
// [endregion]

// [region track-back]
// The opposite question: which cup ends at position p? Replay the operations backwards.
int cupAt(int n, const vector<Op>& ops, int position) {
    long long pos = position - 1;                          // 0-based position at the end
    for (int i = (int)ops.size() - 1; i >= 0; --i) {
        const Op& op = ops[i];
        if (op.kind == 'S') {                              // a swap undoes itself
            if (pos == op.a - 1) pos = op.b - 1;
            else if (pos == op.b - 1) pos = op.a - 1;
        } else {
            pos = (pos + op.a) % n;                        // undo "everything moved left by a"
        }
    }
    return int(pos) + 1;                                   // cup i started at position i
}
// [endregion]

int main() {
    int n = 6;
    vector<Op> ops = {{'S', 1, 4}, {'R', 2, 0}, {'S', 2, 6}, {'R', 9, 0}, {'S', 3, 3}};
    cout << "| after | real row | start index | storage row | cup 4 is at |\n|---|---|---:|---|---:|\n";
    vector<int> cup(n);
    iota(cup.begin(), cup.end(), 1);
    long long start = 0;
    vector<Op> done;
    auto show = [&](const vector<int>& v) { string s; for (int x : v) s += to_string(x) + " "; s.pop_back(); return s; };
    cout << "| (start) | " << show(naiveCups(n, done)) << " | 0 | " << show(cup) << " | 4 |\n";
    for (const Op& op : ops) {
        if (op.kind == 'S') swap(cup[(start + op.a - 1) % n], cup[(start + op.b - 1) % n]);
        else start = (start + op.a) % n;
        done.push_back(op);
        string label = string(1, op.kind) + " " + to_string(op.a) + (op.kind == 'S' ? " " + to_string(op.b) : "");
        cout << "| " << label << " | " << show(naiveCups(n, done)) << " | " << start << " | " << show(cup)
             << " | " << whereIs(n, done, 4) << " |\n";
        assert(naiveCups(n, done) == offsetCups(n, done));
    }
    // Random agreement of all three.
    mt19937_64 rng(20261223);
    int checked = 0;
    for (int t = 0; t < 3000; ++t) {
        int m = 1 + rng() % 9;
        vector<Op> o;
        int q = rng() % 12;
        for (int i = 0; i < q; ++i) {
            if (rng() % 2) o.push_back({'S', (long long)(1 + rng() % m), (long long)(1 + rng() % m)});
            else o.push_back({'R', (long long)(rng() % 40), 0});
        }
        vector<int> a = naiveCups(m, o), b = offsetCups(m, o);
        assert(a == b);
        for (int c = 1; c <= m; ++c) assert(a[whereIs(m, o, c) - 1] == c);
        for (int p = 1; p <= m; ++p) assert(cupAt(m, o, p) == a[p - 1]);
        ++checked;
    }
    cout << "\nrandom games where naive, offset, forward tracking and backward tracking agree: " << checked << " of 3000\n";
    vector<Op> sample = {{'S', 1, 4}, {'R', 2, 0}, {'S', 2, 6}, {'R', 9, 0}};
    cout << "\nafter S 1 4, R 2, S 2 6, R 9 the cup at position 3 is " << cupAt(6, sample, 3) << " and cup 4 is at position " << whereIs(6, sample, 4) << "\n";
}
