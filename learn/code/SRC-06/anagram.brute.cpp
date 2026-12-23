#include <bits/stdc++.h>
using namespace std;
int main() {
    string t, p;
    cin >> t >> p;
    string sp = p;
    sort(sp.begin(), sp.end());
    int count = 0;
    for (size_t i = 0; i + p.size() <= t.size(); ++i) {
        string w = t.substr(i, p.size());
        sort(w.begin(), w.end());                // two strings are anagrams exactly when their sorted forms are equal
        count += w == sp;
    }
    printf("%d\n", count);
}
