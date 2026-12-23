#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("All 20 strings with three '(' and three ')'. A bad string is mirrored up to and including its first dip.\n\n| string | first dip at | mirrored string |\n|:---:|:---:|:---:|\n");
    string s = "((()))"; int good = 0, bad = 0;
    do {
        int h = 0, dip = -1;
        for (int i = 0; i < 6; ++i) { h += s[i] == '(' ? 1 : -1; if (h < 0) { dip = i; break; } }
        if (dip < 0) { ++good; printf("| `%s` | never | |\n", s.c_str()); }
        else {
            string m = s;
            for (int i = 0; i <= dip; ++i) m[i] = m[i] == '(' ? ')' : '(';
            ++bad; printf("| `%s` | step %d | `%s` |\n", s.c_str(), dip + 1, m.c_str());
        }
    } while (next_permutation(s.begin(), s.end()));
    printf("\n%d good and %d bad. Every mirrored string has four '(' and two ')', and there are C(6, 4) = 15 of those.\n", good, bad);
}
