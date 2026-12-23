// LNG-05.07 Trace: all four combinations.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| a | b | `a && b` | `a \\|\\| b` | `!a` | `a != b`, exactly one |\n|---|---|---|---|---|---|\n" << boolalpha;
    for (bool a : {false, true}) for (bool b : {false, true})
        cout << "| " << a << " | " << b << " | " << (a && b) << " | " << (a || b) << " | " << !a << " | " << (a != b) << " |\n";
}
