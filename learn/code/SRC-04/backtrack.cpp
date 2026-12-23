// SRC-04.01: build a solution one choice at a time, and undo each choice when you come back.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region build-and-undo]
// All binary strings of length n in which no two 1s are next to each other.
// `current` is the partly built string. Each call makes a choice, explores, and then removes the choice again.
struct Builder {
    int n;
    string current;
    vector<string> found;
    long long calls = 0;
    explicit Builder(int length) : n(length) {}
    void build() {
        ++calls;
        if ((int)current.size() == n) { found.push_back(current); return; }      // complete: record it
        for (char c : {'0', '1'}) {
            if (c == '1' && !current.empty() && current.back() == '1') continue;   // would put two 1s together
            current.push_back(c);      // choose
            build();                   // explore every way to finish from here
            current.pop_back();        // undo, so the next choice starts from the same state
        }
    }
};
// [endregion]

// [region count-only]
// The same search when only the number of answers matters. No string is built at all:
// the state is just how many positions are left and whether the last one was a 1.
ll countStrings(int left, bool lastWasOne) {
    if (left == 0) return 1;
    ll total = countStrings(left - 1, false);           // put a 0
    if (!lastWasOne) total += countStrings(left - 1, true);   // put a 1, only after a 0
    return total;
}
// [endregion]

// [region forgot-to-undo]
// The classic bug: the choice is made but never taken back. The shared string keeps growing,
// so later branches start from the wrong state.
struct Careless {
    int n;
    string current;
    int complete = 0;
    explicit Careless(int length) : n(length) {}
    void build() {
        if ((int)current.size() >= n) { if ((int)current.size() == n) ++complete; return; }
        for (char c : {'0', '1'}) {
            if (c == '1' && !current.empty() && current.back() == '1') continue;
            current.push_back(c);
            build();
            // missing: current.pop_back();
        }
    }
};
// [endregion]

// [region brute-masks]
// A second opinion: test every one of the 2^n strings directly.
vector<string> bruteStrings(int n) {
    vector<string> out;
    for (int mask = 0; mask < (1 << n); ++mask) {
        string s;
        for (int i = n - 1; i >= 0; --i) s += (mask >> i & 1) ? '1' : '0';    // most significant bit first, so the list is in order
        if (s.find("11") == string::npos) out.push_back(s);
    }
    return out;
}
// [endregion]

int main() {
    Builder b(4);
    b.build();
    cout << "Binary strings of length 4 with no two neighbouring 1s, in the order the search finds them:\n\n";
    for (auto& s : b.found) cout << "- `" << s << "`\n";
    cout << "\nThat is " << b.found.size() << " strings, found with " << b.calls << " calls of build().\n";
    assert(b.found == bruteStrings(4) && b.found.size() == 8);

    cout << "\nHow the number of answers grows:\n\n| length | answers | calls of build() | all strings (2^n) |\n|---:|---:|---:|---:|\n";
    for (int n = 1; n <= 10; ++n) {
        Builder x(n);
        x.build();
        cout << "| " << n << " | " << x.found.size() << " | " << x.calls << " | " << (1 << n) << " |\n";
        assert(x.found == bruteStrings(n));
        assert((ll)x.found.size() == countStrings(n, false));
    }
    Careless bad(4);
    bad.build();
    cout << "\nWithout the undo step the same search counts " << bad.complete << " complete string(s) of length 4, and the right count is 8.\n";
    assert(bad.complete != 8);
    cout << "The checked builder, the counting version and the 2^n loop agree for every length from 1 to 10.\n";
}
