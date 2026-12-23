#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    // [region snippet]
    string before, after;                                  // letters before the cursor, and after it in reverse order
    while (q--) {
        char op, c;
        scanf(" %c", &op);
        if (op == 'I') { scanf(" %c", &c); before += c; }
        else if (op == 'L') { if (!before.empty()) { after += before.back(); before.pop_back(); } }
        else if (op == 'R') { if (!after.empty()) { before += after.back(); after.pop_back(); } }
        else if (!before.empty()) before.pop_back();
    }
    reverse(after.begin(), after.end());
    string s = before + after;
    puts(s.empty() ? "(empty)" : s.c_str());
    // [endregion]
}
