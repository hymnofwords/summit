// LNG-06.05 Story: express handled as its own case, so a free standard delivery is forgotten. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    int total, member, express;
    cin >> total >> member >> express;
    int cost;
    if (express == 1) {
        cost = 495 + 800;
    } else if (total >= 5000) {
        cost = 0;
    } else if (member == 1 && total >= 3000) {
        cost = 0;
    } else {
        cost = 495;
    }
    cout << cost << "\n";
    // [endregion]
}
