#include <bits/stdc++.h>
using namespace std;
static char s[300005], st[300005];
int main() {
    scanf("%s", s);
    int n = strlen(s), top = 0;
    auto mate = [](char c) { return c == ')' ? '(' : c == ']' ? '[' : '{'; };
    for (int i = 0; i < n; ++i) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') st[top++] = c;
        else if (top == 0 || st[top - 1] != mate(c)) { printf("BAD %d\n", i + 1); return 0; }
        else --top;
    }
    if (top == 0) puts("OK"); else printf("BAD %d\n", n + 1);
}
