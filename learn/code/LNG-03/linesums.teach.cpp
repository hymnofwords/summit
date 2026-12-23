// LNG-03.05 Example 2: every line holds some numbers, and nobody says how many. Print each line's sum.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region linesums]
    string line;
    while (getline(cin, line)) {         // one round per line, until the input ends
        stringstream numbers(line);
        long long sum = 0, x;
        while (numbers >> x) sum += x;   // one round per number on this line
        cout << sum << "\n";
    }
    // [endregion]
}
