// LNG-03.05 Example 1: n song titles, one per line; print each title's word count and length.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region titles]
    int n;
    cin >> n;
    string rest;
    getline(cin, rest);                  // finish the first line: take its line end

    for (int i = 0; i < n; i++) {
        string title;
        getline(cin, title);             // the whole line, spaces included
        stringstream words(title);       // a small input stream made from this one line
        string word;
        int count = 0;
        while (words >> word) count++;   // the loop of section 04, but over one line
        cout << count << " " << title.size() << "\n";
    }
    // [endregion]
}
