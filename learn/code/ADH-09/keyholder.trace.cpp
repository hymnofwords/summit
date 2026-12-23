#include <bits/stdc++.h>
using namespace std;

int main() {
    // five people; person 4 is the keyholder. knows[a][b]
    vector<string> k{"01010", "00110", "10011", "00000", "01110"};
    int n = 5, q = 0, c = 1;
    printf("Five people. Person 4 is known by everyone and knows nobody, but the program does not know that.\n\n");
    printf("| question | ask | reply | what it rules out | candidate after |\n|---:|---|---|---|---:|\n");
    auto knows = [&](int a, int b) { return k[a - 1][b - 1] == '1'; };
    for (int o = 2; o <= n; ++o) {
        bool y = knows(c, o);
        int out = y ? c : o;
        if (y) c = o;
        printf("| %d | does %d know %d? | %s | person %d | %d |\n", ++q, y ? out : c, y ? c : o, y ? "yes" : "no", out, c);
    }
    printf("\n| question | ask | reply | verdict |\n|---:|---|---|---|\n");
    for (int o = 1; o <= n; ++o) {
        if (o == c) continue;
        printf("| %d | does %d know %d? | %s | must be no |\n", ++q, c, o, knows(c, o) ? "yes" : "no");
        printf("| %d | does %d know %d? | %s | must be yes |\n", ++q, o, c, knows(o, c) ? "yes" : "no");
    }
    printf("\nPerson %d passes. Questions: %d = 3 x (5 - 1).\n", c, q);
}
