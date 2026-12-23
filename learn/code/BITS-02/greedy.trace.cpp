#include <bits/stdc++.h>
using namespace std;
// Biggest AND of 3 numbers among 12, 10, 15, 9, 6, built from the top bit.
string bin(int x) { string b; for (int k = 3; k >= 0; --k) b += char('0' + (x >> k & 1)); return b; }
int main() {
    vector<int> a = {12, 10, 15, 9, 6};
    int k = 3, answer = 0;
    printf("numbers: 12 = 1100, 10 = 1010, 15 = 1111, 9 = 1001, 6 = 0110; pick k = 3\n\n");
    printf("| bit | candidate | numbers containing it | count | enough (>= 3)? | answer after |\n|---:|:---:|---|---:|:---:|:---:|\n");
    for (int b = 3; b >= 0; --b) {
        int cand = answer | (1 << b), count = 0; string who;
        for (int x : a) if ((x & cand) == cand) { ++count; who += (who.empty() ? "" : ", ") + to_string(x); }
        bool ok = count >= k;
        if (ok) answer = cand;
        printf("| %d | %s | %s | %d | %s | %s |\n", b, bin(cand).c_str(), who.empty() ? "none" : who.c_str(), count, ok ? "yes" : "no", bin(answer).c_str());
    }
    printf("\nbiggest AND = %d (for example 12 & 10 & 15 = 8)\n", answer);
}
