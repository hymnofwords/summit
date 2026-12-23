#include <bits/stdc++.h>
using namespace std;
int main() {
    static char buf[300000];
    int n, k;
    scanf("%d %d %s", &n, &k, buf);
    string p = (string(buf) == "-") ? "" : string(buf);
    string s;
    auto fits = [&](char ch) {
        int sz = s.size();
        return ch >= 'a' && ch < 'a' + k && !(sz >= 1 && s[sz - 1] == ch) && !(sz >= 2 && s[sz - 2] == ch);
    };
    for (char ch : p) {
        if (!fits(ch)) { printf("-1\n"); return 0; }
        s.push_back(ch);
    }
    int fixedLen = s.size();
    vector<int> nextTry(n + 2, 0);                              // backtracking with an explicit stack: next letter to try at each position
    int pos = fixedLen;
    nextTry[pos] = 0;
    while (pos < n) {
        bool placed = false;
        for (int c = nextTry[pos]; c < k && !placed; ++c)
            if (fits('a' + c)) {
                s.push_back('a' + c);
                nextTry[pos] = c + 1;
                nextTry[pos + 1] = 0;
                ++pos;
                placed = true;
            }
        if (placed) continue;
        if (pos == fixedLen) { printf("-1\n"); return 0; }
        s.pop_back();
        --pos;
    }
    printf("%s\n", s.c_str());
}
