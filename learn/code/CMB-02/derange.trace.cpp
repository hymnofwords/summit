#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("The nine derangements of four letters, grouped by where the first position's letter came from.\n\n| permutation (letter placed at positions 1234) | letter at position 1 | does letter 1 sit at that letter's position? | case |\n|:---:|:---:|:---:|:---|\n");
    string p = "1234"; int two = 0, other = 0;
    do {
        bool ok = true;
        for (int i = 0; i < 4; ++i) ok = ok && p[i] != '1' + i;
        if (!ok) continue;
        int j = p[0] - '1';
        bool swap2 = p[j] == '1';
        swap2 ? ++two : ++other;
        printf("| %s | %c | %s | %s |\n", p.c_str(), p[0], swap2 ? "yes" : "no", swap2 ? "swapped pair, rest is D(2)" : "longer cycle, rest is D(3)");
    } while (next_permutation(p.begin(), p.end()));
    printf("\n%d swapped-pair rows = 3 x D(2), and %d others = 3 x D(3). Total 9 = 3 x (2 + 1).\n", two, other);
}
