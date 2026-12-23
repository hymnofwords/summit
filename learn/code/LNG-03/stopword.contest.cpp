// LNG-03.04 Example 2, the simpler way: read every token as a word.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region stopword]
    long long sum = 0;
    string word, owner;
    while (cin >> word && word != "end") sum += stoi(word);   // stoi: text to int
    cin >> owner;
    cout << owner << " " << sum << "\n";
    // [endregion]
}
