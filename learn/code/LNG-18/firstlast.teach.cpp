// firstlast: n records "name score". For every distinct name, in alphabetical order, print
// "name first last": the first score and the last score recorded under that name.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
struct Span {
    int first, last;
};

map<string, Span> firstAndLast(const vector<pair<string, int>>& records) {
    map<string, Span> book;
    for (const auto& [name, score] : records) {
        auto [it, fresh] = book.try_emplace(name, Span{score, score});   // stored only if the name is new
        if (!fresh) it->second.last = score;                              // the name was there: only "last" moves
    }
    return book;
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<pair<string, int>> records;
    for (int i = 0; i < n; ++i) {
        char buf[64];
        int s;
        scanf("%63s %d", buf, &s);
        records.emplace_back(buf, s);
    }
    for (const auto& [name, sp] : firstAndLast(records)) printf("%s %d %d\n", name.c_str(), sp.first, sp.last);
}
