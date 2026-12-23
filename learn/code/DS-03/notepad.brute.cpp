#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    vector<string> states{""};                               // every text we have been in, and where we are now
    int at = 0;
    while (q--) {
        char c[4];
        scanf("%s", c);
        if (c[0] == 'T') {
            char x[4];
            scanf("%s", x);
            string nt = states[at] + x[0];
            states.resize(at + 1);
            states.push_back(nt);
            ++at;
        } else if (c[0] == 'B') {
            if (states[at].empty()) continue;
            string nt = states[at].substr(0, states[at].size() - 1);
            states.resize(at + 1);
            states.push_back(nt);
            ++at;
        } else if (c[0] == 'U') {
            if (at > 0) --at;
        } else {
            if (at + 1 < (int)states.size()) ++at;
        }
    }
    puts(states[at].empty() ? "-" : states[at].c_str());
}
