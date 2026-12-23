#include <bits/stdc++.h>
using namespace std;
int main() {
    string s, p;
    cin >> s >> p;
    string sp = p;
    sort(sp.begin(), sp.end());
    int found = 0;
    for (size_t i = 0; i + p.size() <= s.size(); ++i) {
        string w = s.substr(i, p.size());
        sort(w.begin(), w.end());
        found += w == sp;
    }
    printf("%d\n", found);
}
