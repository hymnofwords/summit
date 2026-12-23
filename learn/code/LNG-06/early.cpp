// LNG-06.02 Answer the special cases first and stop, so the main case needs no nesting.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region early]
    long long total, people;
    cin >> total >> people;
    if (people == 0) {
        cout << "nobody to share with\n";
        return 0;                      // the program ends here
    }
    if (total < 0) {
        cout << "a debt, not a share\n";
        return 0;
    }
    cout << total / people << " each, " << total % people << " left\n";
    // [endregion]
}
