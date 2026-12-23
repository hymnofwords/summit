#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    string s;
    size_t cur = 0;
    while (q--) {
        char op, c;
        scanf(" %c", &op);
        if (op == 'I') { scanf(" %c", &c); s.insert(s.begin() + cur, c); ++cur; }
        else if (op == 'L') { if (cur > 0) --cur; }
        else if (op == 'R') { if (cur < s.size()) ++cur; }
        else if (cur > 0) { s.erase(s.begin() + cur - 1); --cur; }
    }
    puts(s.empty() ? "(empty)" : s.c_str());
}
