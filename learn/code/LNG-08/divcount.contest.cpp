// LNG-08.02 Example 1 (contest): harmonic jump j += i counts multiples directly in O(n log n).
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region divcount]
    int n;
    cin >> n;
    long long pairs = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = i; j <= n; j += i) {  // visits floor(n / i) multiples
            pairs++;
        }
    }
    cout << pairs << "\n";
    // [endregion]
}
