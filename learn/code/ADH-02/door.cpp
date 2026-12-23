// Counters and flags for ADH-02.03: a door log, then runs of equal letters.
#include <bits/stdc++.h>
using namespace std;

// [region door-log]
// E = a person enters, X = a person leaves. The hall holds at most `capacity` people.
struct DoorReport {
    int inside = 0;          // counter: people in the hall now
    int peak = 0;            // counter: the largest value `inside` ever had
    bool wasFull = false;    // flag: set once the hall was full, never cleared
    int emptied = 0;         // counter: how many times the hall went from busy to empty
    int ignored = 0;         // counter: exits when nobody was inside
};

DoorReport run(const string& log, int capacity) {
    DoorReport r;
    for (char c : log) {
        if (c == 'E') {
            ++r.inside;
            r.peak = max(r.peak, r.inside);
            if (r.inside >= capacity) r.wasFull = true;
        } else if (r.inside == 0) {
            ++r.ignored;                       // an exit with an empty hall changes nothing
        } else {
            --r.inside;
            if (r.inside == 0) ++r.emptied;
        }
    }
    return r;
}
// [endregion]

// [region runs]
// Longest run of equal letters, and how many runs there are.
pair<int, int> runs(const string& s) {
    int longest = 0, current = 0, count = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        if (i > 0 && s[i] == s[i - 1]) ++current;
        else { current = 1; ++count; }          // a new run starts here
        longest = max(longest, current);        // update at every step, so the last run is counted too
    }
    return {longest, count};
}
// [endregion]

// The tempting version: close a run only when the next letter differs.
pair<int, int> runsForgetLast(const string& s) {
    int longest = 0, current = 0, count = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        if (i > 0 && s[i] != s[i - 1]) {
            longest = max(longest, current);
            current = 0;
            ++count;
        }
        ++current;
    }
    return {longest, count};
}

int main() {
    string log = "EEXEXXXEEEXEXX";
    int capacity = 3;
    cout << "| step | event | inside | peak | was full | emptied | ignored |\n|---:|:---:|---:|---:|:---:|---:|---:|\n";
    for (size_t i = 1; i <= log.size(); ++i) {
        DoorReport r = run(log.substr(0, i), capacity);
        cout << "| " << i << " | " << log[i - 1] << " | " << r.inside << " | " << r.peak << " | "
             << (r.wasFull ? "yes" : "no") << " | " << r.emptied << " | " << r.ignored << " |\n";
    }
    cout << "\n| text | longest run | runs | forgot the last run: longest | forgot: runs |\n|---|---:|---:|---:|---:|\n";
    for (string s : {"aabbbc", "aabbbb", "abcd", "zzzzz", "a"}) {
        auto good = runs(s);
        auto bad = runsForgetLast(s);
        cout << "| " << s << " | " << good.first << " | " << good.second << " | " << bad.first << " | " << bad.second << " |\n";
    }
}
