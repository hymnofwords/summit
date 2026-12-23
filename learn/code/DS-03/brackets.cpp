// DS-03.02: matching brackets and evaluating postfix expressions, both with a stack of "things still waiting".
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region match-brackets]
// Returns 0 when the string is balanced. Otherwise returns the length of the shortest prefix that can never be
// completed to a balanced string: the position of a closing bracket with no partner, or n + 1 when the string
// ends with brackets still open.
int firstProblem(const string& s) {
    string open = "([{", close = ")]}";
    vector<char> stack;                                   // the opening brackets that still wait for a partner
    for (int i = 0; i < (int)s.size(); ++i) {
        size_t kind = open.find(s[i]);
        if (kind != string::npos) { stack.push_back(s[i]); continue; }
        if (stack.empty() || open.find(stack.back()) != close.find(s[i])) return i + 1;   // nothing to close, or wrong type
        stack.pop_back();
    }
    return stack.empty() ? 0 : (int)s.size() + 1;
}
// [endregion]

// [region partners]
// For a balanced string: partner[i] is the position of the bracket that pairs with bracket i, and the deepest nesting.
// The stack holds positions, not letters, so a close bracket can name its partner.
struct Pairs { vector<int> partner; int depth = 0; };
Pairs pairUp(const string& s) {
    Pairs r;
    r.partner.assign(s.size(), -1);
    vector<int> waiting;
    for (int i = 0; i < (int)s.size(); ++i) {
        if (s[i] == '(' || s[i] == '[' || s[i] == '{') {
            waiting.push_back(i);
            r.depth = max(r.depth, (int)waiting.size());
        } else {
            int j = waiting.back();
            waiting.pop_back();
            r.partner[i] = j;
            r.partner[j] = i;
        }
    }
    return r;
}
// [endregion]

// [region postfix]
// Evaluate a postfix (reverse Polish) expression: numbers are pushed, an operator takes the top two numbers.
// Tokens are separated by spaces. The stack holds the values that wait for their operator.
ll evalPostfix(const string& expr) {
    vector<ll> values;
    istringstream in(expr);
    string tok;
    while (in >> tok) {
        if (tok == "+" || tok == "-" || tok == "*") {
            ll b = values.back(); values.pop_back();      // the later operand sits on top
            ll a = values.back(); values.pop_back();
            values.push_back(tok == "+" ? a + b : tok == "-" ? a - b : a * b);
        } else {
            values.push_back(stoll(tok));
        }
    }
    assert(values.size() == 1);
    return values[0];
}
// [endregion]

// [region reduce-check]
// A second opinion that uses no stack: keep deleting adjacent matching pairs "()" "[]" "{}" until nothing changes.
// What is left is the part of the string that can never be matched.
string reduced(string s) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (const char* pair : {"()", "[]", "{}"}) {
            size_t p;
            while ((p = s.find(pair)) != string::npos) { s.erase(p, 2); changed = true; }
        }
    }
    return s;
}
bool balancedByReduction(const string& s) { return reduced(s).empty(); }
// [endregion]

int main() {
    cout << "First problem in a bracket string (0 means balanced):\n\n| text | answer | why |\n|---|---:|---|\n";
    struct Row { string s; int want; const char* why; };
    for (const Row& r : vector<Row>{
             {"([]{})", 0, "every closer meets its opener"},
             {"([)]", 3, "the ) arrives while [ is on top"},
             {"())", 3, "a closer with nothing open"},
             {"((]", 3, "wrong type of closer"},
             {"(()", 4, "ends with one bracket still open"},
             {"", 0, "nothing to match"}}) {
        int got = firstProblem(r.s);
        cout << "| `" << (r.s.empty() ? string("(empty)") : r.s) << "` | " << got << " | " << r.why << " |\n";
        assert(got == r.want);
    }
    string t = "{[()()]}";
    Pairs p = pairUp(t);
    cout << "\nPartners in `" << t << "` (position of the bracket it pairs with):";
    for (int i = 0; i < (int)t.size(); ++i) cout << " " << i << "->" << p.partner[i];
    cout << "\nDeepest nesting: " << p.depth << ".\n";
    assert(p.depth == 3 && p.partner[0] == 7 && p.partner[1] == 6 && p.partner[2] == 3 && p.partner[4] == 5);

    cout << "\nPostfix expressions (each number is pushed, each operator uses the top two):\n\n| postfix | value |\n|---|---:|\n";
    struct Ex { string e; ll v; };
    for (const Ex& x : vector<Ex>{{"2 6 3 * +", 20}, {"2 6 + 3 *", 24}, {"4 1 2 3 * + 5 - *", 8}, {"10 4 - 3 -", 3}}) {
        ll got = evalPostfix(x.e);
        cout << "| `" << x.e << "` | " << got << " |\n";
        assert(got == x.v);
    }

    // Random strings: the stack answer must agree with the reduction answer, and a reported position must be a dead prefix.
    mt19937 rng(20270105);
    int balanced = 0, total = 0;
    for (int iter = 0; iter < 20000; ++iter) {
        int n = rng() % 13;
        string s;
        if (iter % 2 == 0) {                              // build a balanced string, then maybe damage it
            vector<char> w;
            for (int i = 0; i < n; ++i) {
                if (!w.empty() && rng() % 2) { s += (w.back() == '(' ? ')' : w.back() == '[' ? ']' : '}'); w.pop_back(); }
                else { char c = "([{"[rng() % 3]; w.push_back(c); s += c; }
            }
            while (!w.empty()) { s += (w.back() == '(' ? ')' : w.back() == '[' ? ']' : '}'); w.pop_back(); }
            if (!s.empty() && rng() % 3 == 0) s[rng() % s.size()] = "()[]{}"[rng() % 6];
        } else {
            for (int i = 0; i < n; ++i) s += "()[]{}"[rng() % 6];
        }
        int got = firstProblem(s);
        assert((got == 0) == balancedByReduction(s));
        if (got > 0 && got <= (int)s.size()) {
            bool dead = false;
            for (char c : reduced(s.substr(0, got))) dead |= c == ')' || c == ']' || c == '}';   // the prefix is dead: a closer is left
            assert(dead);
            for (char c : reduced(s.substr(0, got - 1))) assert(c != ')' && c != ']' && c != '}');   // the one before is alive
        }
        balanced += got == 0;
        ++total;
    }
    cout << "\nThe stack scan agreed with pair reduction on " << total << " random strings (" << balanced << " were balanced).\n";
}
