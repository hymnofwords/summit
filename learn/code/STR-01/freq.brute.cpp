#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    int bestCount = -1;
    char bestLetter = 'a';
    for (char c = 'a'; c <= 'z'; ++c) {
        int k = 0;
        for (char x : s) if (x == c) ++k;
        if (k > bestCount) { bestCount = k; bestLetter = c; }
    }
    printf("%c %d\n", bestLetter, bestCount);
}
