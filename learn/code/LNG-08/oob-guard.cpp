// LNG-08.05: always guard i + 1 < n on the LEFT of && before reading a[i + 1].
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region guard]
    vector<int> a = {3, 3, 5, 5, 5, 2};
    int n = (int)a.size();
    int sameNext = 0;
    for (int i = 0; i < n; i++) {
        if (i + 1 < n && a[i] == a[i + 1]) {   // i + 1 < n runs first
            sameNext++;
        }
    }
    cout << sameNext << "\n";
    // [endregion]
}
