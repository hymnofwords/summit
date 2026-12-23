// LNG-06.02 Nested if and && are the same, until an else is added.
#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| `member` | `total` | Nested `if` with `else` | `&&` with `else` |\n|---|---:|---|---|\n";
    for (int member : {1, 0})
        for (int total : {6000, 2000}) {
            // [region nest]
            string nested, joined;
            if (member == 1) {
                if (total >= 5000) {
                    nested = "gift";
                } else {
                    nested = "no gift";
                }
            }                          // not a member: nested stays empty
            if (member == 1 && total >= 5000) {
                joined = "gift";
            } else {
                joined = "no gift";
            }
            // [endregion]
            cout << "| " << member << " | " << total << " | " << (nested.empty() ? "(nothing)" : nested) << " | " << joined << " |\n";
        }
}
