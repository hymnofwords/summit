#include <bits/stdc++.h>
using namespace std;
// Reduce by deleting adjacent matching pairs until nothing changes. A prefix is dead when a closer is left over.
static string reduced(string s) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (const char* p : {"()", "[]", "{}"}) {
            size_t q;
            while ((q = s.find(p)) != string::npos) { s.erase(q, 2); changed = true; }
        }
    }
    return s;
}
int main() {
    char buf[1000];
    scanf("%s", buf);
    string s(buf);
    for (size_t i = 1; i <= s.size(); ++i) {
        for (char c : reduced(s.substr(0, i)))
            if (c == ')' || c == ']' || c == '}') { printf("BAD %zu\n", i); return 0; }
    }
    if (reduced(s).empty()) puts("OK"); else printf("BAD %zu\n", s.size() + 1);
}
