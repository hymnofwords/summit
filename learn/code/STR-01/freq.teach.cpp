// freq: a lowercase string. Print the most frequent letter (smallest letter on ties) and its count.
#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    array<int, 26> count{};
    for (char c : s) ++count[c - 'a'];
    int best = 0;
    for (int i = 1; i < 26; ++i)
        if (count[i] > count[best]) best = i;
    printf("%c %d\n", 'a' + best, count[best]);
}
