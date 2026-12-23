// editor: a text starts empty with the cursor at its end. q commands follow.
//   "I c" inserts the letter c at the cursor (the cursor stays after it). "L" and "R" move the cursor one place left or right (ignored at the ends).
//   "B" deletes the letter just before the cursor (ignored if there is none). Print the final text, or (empty) if there is none.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
string edit(const vector<pair<char, char>>& commands) {
    list<char> text;
    auto cursor = text.end();                          // the cursor sits before this element; iterators of a list stay valid
    for (auto [op, c] : commands) {
        if (op == 'I') text.insert(cursor, c);         // insert before the cursor, O(1)
        else if (op == 'L') { if (cursor != text.begin()) --cursor; }
        else if (op == 'R') { if (cursor != text.end()) ++cursor; }
        else if (op == 'B') { if (cursor != text.begin()) text.erase(prev(cursor)); }
    }
    return string(text.begin(), text.end());
}
// [endregion]

int main() {
    int q;
    scanf("%d", &q);
    vector<pair<char, char>> commands;
    while (q--) {
        char op, c = 0;
        scanf(" %c", &op);
        if (op == 'I') scanf(" %c", &c);
        commands.push_back({op, c});
    }
    string s = edit(commands);
    puts(s.empty() ? "(empty)" : s.c_str());
}
