#include <iostream>
#include <string>
using namespace std;

// [region caesar]
char shiftChar(char c, int k) {
    if (c >= 'a' && c <= 'z') {
        int pos = ((c - 'a') + k) % 26;
        if (pos < 0) pos += 26;
        return (char)('a' + pos);
    }
    if (c >= 'A' && c <= 'Z') {
        int pos = ((c - 'A') + k) % 26;
        if (pos < 0) pos += 26;
        return (char)('A' + pos);
    }
    return c;
}
// [endregion]

int main() {
    int k;
    string s;
    cin >> k >> s;
    for (char& ch : s) ch = shiftChar(ch, k);
    cout << s << '\n';
}
