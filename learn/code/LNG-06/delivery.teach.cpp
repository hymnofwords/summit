// LNG-06.05 Example 1: delivery cost from a statement with three rules, written as two independent questions.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region delivery]
    int total, member, express;
    cin >> total >> member >> express;     // total in cents, member and express are 0 or 1
    int cost;
    if (total >= 5000 || (member == 1 && total >= 3000)) {
        cost = 0;                          // standard delivery is free
    } else {
        cost = 495;
    }
    if (express == 1) {                    // a second, separate question
        cost += 800;                       // express is never free
    }
    cout << cost << "\n";
    // [endregion]
}
