// LNG-06.05 Example 1, contest version.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region delivery]
    int total, member, express;
    cin >> total >> member >> express;
    bool freeStandard = total >= 5000 || (member && total >= 3000);
    cout << (freeStandard ? 0 : 495) + 800 * express << "\n";
    // [endregion]
}
