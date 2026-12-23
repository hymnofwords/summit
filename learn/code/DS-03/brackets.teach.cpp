// brackets: one line of ( ) [ ] { }. Print OK if it is balanced. Otherwise print BAD i, where i is the length of the
// shortest prefix that can never be completed to a balanced string (n + 1 when the string only ends with openers still waiting).
#include <bits/stdc++.h>
using namespace std;
int main() {
    static char buf[300000];
    scanf("%s", buf);
    string s(buf);
    string open = "([{", close = ")]}";
    vector<char> waiting;                                     // openers that still need their closer
    for (int i = 0; i < (int)s.size(); ++i) {
        if (open.find(s[i]) != string::npos) { waiting.push_back(s[i]); continue; }
        if (waiting.empty() || open.find(waiting.back()) != close.find(s[i])) { printf("BAD %d\n", i + 1); return 0; }
        waiting.pop_back();
    }
    if (waiting.empty()) printf("OK\n"); else printf("BAD %d\n", (int)s.size() + 1);
}
