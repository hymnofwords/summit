#include <bits/stdc++.h>
using namespace std;
// Exact cover of the columns 1..5 by these sets; at each step, how many sets could still cover each column?
vector<int> sets = {0b00011, 0b01100, 0b10000, 0b00101, 0b11010, 0b11000, 0b00010};
const char* names = "ABCDEFG";
string show(int s) { string r; for (int i = 0; i < 5; ++i) if (s >> i & 1) r += (r.empty() ? "" : ",") + to_string(i + 1); return "{" + r + "}"; }
int main() {
    int covered = 0;
    for (int round = 1; round <= 3; ++round) {
        printf("**Step %d.** Covered so far: %s\n\n| column | sets that could still cover it | count |\n|---:|---|---:|\n", round, covered ? show(covered).c_str() : "nothing");
        int bestC = -1, bestN = 99;
        for (int c = 0; c < 5; ++c) {
            if (covered >> c & 1) continue;
            string who; int n = 0;
            for (size_t i = 0; i < sets.size(); ++i) if ((sets[i] >> c & 1) && !(sets[i] & covered)) { who += string(who.empty() ? "" : ", ") + names[i] + show(sets[i]); ++n; }
            printf("| %d | %s | %d |\n", c + 1, who.empty() ? "none" : who.c_str(), n);
            if (n < bestN) { bestN = n; bestC = c; }
        }
        printf("\nBranch on column %d (only %d choice%s).", bestC + 1, bestN, bestN == 1 ? "" : "s");
        int pick = -1;
        for (size_t i = 0; i < sets.size(); ++i) if ((sets[i] >> bestC & 1) && !(sets[i] & covered)) { pick = i; break; }
        printf(" Take %c%s.\n\n", names[pick], show(sets[pick]).c_str());
        covered |= sets[pick];
    }
}
