#include <iostream>
#include <string>
using namespace std;

// [region caesar]
string applyCaesar(string s, int k) {
    k = ((k % 26) + 26) % 26;
    for (char& c : s) {
        if ('a' <= c && c <= 'z') c = (char)('a' + (c - 'a' + k) % 26);
        else if ('A' <= c && c <= 'Z') c = (char)('A' + (c - 'A' + k) % 26);
    }
    return s;
}
// [endregion]

int main() {
    int k; string s; cin >> k >> s;
    cout << applyCaesar(s, k) << '\n';
}
