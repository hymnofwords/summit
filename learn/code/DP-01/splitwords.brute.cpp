#include <bits/stdc++.h>
using namespace std;
string text;
vector<string> words;
long long go(size_t pos) {                                  // plain recursion, no table: every cut is tried
    if (pos == text.size()) return 1;
    long long total = 0;
    for (auto& w : words)
        if (text.compare(pos, w.size(), w) == 0 && pos + w.size() <= text.size()) total += go(pos + w.size());
    return total;
}
int main() {
    int m;
    cin >> text >> m;
    words.resize(m);
    for (auto& w : words) cin >> w;
    printf("%lld\n", go(0) % 1000000007);
}
