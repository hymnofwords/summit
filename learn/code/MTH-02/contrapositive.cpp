// Check, on a range of integers, that "P implies Q" and its contrapositive always agree, and that the converse does not.
#include <bits/stdc++.h>
using namespace std;

bool implies(bool p, bool q) { return !p || q; }

int main() {
    // Claim A: if n*n is even then n is even.
    int agreeA = 0, total = 0, converseFailsA = 0;
    // Claim B: if n is divisible by 4 then n is even.   Its converse: if n is even then n is divisible by 4.
    int claimB = 0, converseB = 0, firstBreak = 0;
    for (int n = -50; n <= 50; ++n) {
        ++total;
        bool P = (n * n) % 2 == 0, Q = n % 2 == 0;
        bool direct = implies(P, Q), contra = implies(!Q, !P);
        if (direct == contra) ++agreeA;
        if (!implies(Q, P)) ++converseFailsA;
        bool P2 = n % 4 == 0, Q2 = n % 2 == 0;
        if (implies(P2, Q2)) ++claimB;
        if (implies(Q2, P2)) ++converseB; else if (!firstBreak && n > 0) firstBreak = n;
    }
    cout << "| statement | true for how many of the " << total << " integers |\n|---|---:|\n";
    cout << "| A: if n*n is even then n is even | " << agreeA << " (same as its contrapositive on all " << agreeA << ") |\n";
    cout << "| A converse: if n is even then n*n is even | " << total - converseFailsA << " |\n";
    cout << "| B: if 4 divides n then n is even | " << claimB << " |\n";
    cout << "| B converse: if n is even then 4 divides n | " << converseB << ", first break at n = " << firstBreak << " |\n";
}
