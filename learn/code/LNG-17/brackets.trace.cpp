#include <bits/stdc++.h>
using namespace std;

void run(const string& s) {
    cout << "\nInput `" << s << "`\n\n| read | stack after | verdict |\n|---|---|---|\n";
    vector<char> st;
    for (char c : s) {
        string verdict = "";
        if (c == '(' || c == '[' || c == '{') st.push_back(c);
        else if (st.empty()) { verdict = "closes nothing: wrong"; }
        else {
            char o = st.back(); st.pop_back();
            bool ok = (c == ')' && o == '(') || (c == ']' && o == '[') || (c == '}' && o == '{');
            verdict = ok ? "matches `" + string(1, o) + "`" : "meets `" + string(1, o) + "`: wrong";
        }
        cout << "| `" << c << "` | `" << (st.empty() ? string("(empty)") : string(st.begin(), st.end())) << "` | " << verdict << " |\n";
        if (verdict.find("wrong") != string::npos) return;
    }
    cout << "| end | `" << (st.empty() ? string("(empty)") : string(st.begin(), st.end())) << "` | " << (st.empty() ? "correct" : "wrong: left open") << " |\n";
}

int main() { run("([]{})"); run("([)]"); }
