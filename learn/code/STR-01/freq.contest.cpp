#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    vector<pair<int, char>> items;                 // (negated count, letter): sorting puts the answer first
    for (char c = 'a'; c <= 'z'; ++c) items.push_back({-(int)count(s.begin(), s.end(), c), c});
    sort(items.begin(), items.end());
    printf("%c %d\n", items[0].second, -items[0].first);
}
