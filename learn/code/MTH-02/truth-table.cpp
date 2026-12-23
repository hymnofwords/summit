// The four sentences built from "if P then Q", for all four settings of P and Q.
#include <bits/stdc++.h>
using namespace std;

// [region implies]
bool implies(bool p, bool q) {
    return !p || q;                    // false only in one case: P true and Q false
}
// [endregion]

const char* tf(bool b) { return b ? "T" : "F"; }

int main() {
    cout << "| P | Q | P implies Q | Q implies P (converse) | not P implies not Q (inverse) | not Q implies not P (contrapositive) | P iff Q |\n";
    cout << "|---|---|---|---|---|---|---|\n";
    for (int p = 1; p >= 0; --p)
        for (int q = 1; q >= 0; --q)
            cout << "| " << tf(p) << " | " << tf(q) << " | " << tf(implies(p, q)) << " | " << tf(implies(q, p)) << " | "
                 << tf(implies(!p, !q)) << " | " << tf(implies(!q, !p)) << " | " << tf(p == q) << " |\n";
}
