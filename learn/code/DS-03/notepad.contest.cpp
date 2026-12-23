#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    string t;
    vector<char> kindU, kindR;
    vector<char> chU, chR;
    while (q--) {
        char c[4], x[4];
        scanf("%s", c);
        if (c[0] == 'T') {
            scanf("%s", x);
            t += x[0]; kindU.push_back('T'); chU.push_back(x[0]); kindR.clear(); chR.clear();
        } else if (c[0] == 'B') {
            if (t.empty()) continue;
            kindU.push_back('E'); chU.push_back(t.back()); t.pop_back(); kindR.clear(); chR.clear();
        } else if (c[0] == 'U') {
            if (kindU.empty()) continue;
            char k = kindU.back(), ch = chU.back(); kindU.pop_back(); chU.pop_back();
            if (k == 'T') t.pop_back(); else t += ch;
            kindR.push_back(k); chR.push_back(ch);
        } else {
            if (kindR.empty()) continue;
            char k = kindR.back(), ch = chR.back(); kindR.pop_back(); chR.pop_back();
            if (k == 'T') t += ch; else t.pop_back();
            kindU.push_back(k); chU.push_back(ch);
        }
    }
    puts(t.empty() ? "-" : t.c_str());
}
