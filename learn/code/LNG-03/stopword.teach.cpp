// LNG-03.04 Example 2: numbers, then the word "end", then a name.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region stopword]
    long long sum = 0;
    int x;
    while (cin >> x) sum += x;       // fails at the word "end"

    cin.clear();                     // forget the failure, so that reading works again
    string word, owner;
    cin >> word >> owner;            // "end" is still waiting, then the name
    cout << owner << " " << sum << "\n";
    // [endregion]
}
