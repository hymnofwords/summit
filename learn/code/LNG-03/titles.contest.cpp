// LNG-03.05 Example 1, contest version: a word starts where a letter follows a space.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region titles]
    int n;
    cin >> n;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');   // drop the rest of the first line
    string s;
    while (n-- && getline(cin, s)) {
        int words = 0;
        for (size_t i = 0; i < s.size(); i++)
            if (s[i] != ' ' && (i == 0 || s[i - 1] == ' ')) words++;
        cout << words << " " << s.size() << "\n";
    }
    // [endregion]
}
