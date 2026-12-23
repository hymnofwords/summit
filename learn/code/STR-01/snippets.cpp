// Short pieces quoted in STR-01. Each region compiles and is checked by the asserts in main.
#include <bits/stdc++.h>
using namespace std;

// [region char-index]
// Turn a letter into a cell number, whatever its case. Capitals and lowercase letters share one cell.
int letterIndex(char c) { return tolower((unsigned char)c) - 'a'; }
// [endregion]

// [region frequency-256]
// For text that may hold any character: one cell per possible byte. Cast to unsigned char first,
// because a plain char can be negative for bytes above 127, and a negative index is out of range.
array<int, 256> countBytes(const string& s) {
    array<int, 256> count{};
    for (char c : s) ++count[(unsigned char)c];
    return count;
}
// [endregion]

int main() {
    assert(letterIndex('a') == 0 && letterIndex('Z') == 25 && letterIndex('q') == letterIndex('Q'));
    array<int, 256> c = countBytes("a b!a");
    assert(c['a'] == 2 && c[' '] == 1 && c['!'] == 1 && c['z'] == 0);
    string odd = "caf\xC3\xA9";                    // two bytes above 127 appear in UTF-8 text
    array<int, 256> d = countBytes(odd);
    assert(d[0xC3] == 1 && d[0xA9] == 1);
    cout << "snippets ok\n";
}
