// flips: a strip of 0/1 cells. One move flips two neighbouring cells. Print the fewest moves that make every cell 0, or -1.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    static char buf[300000];
    scanf("%s", buf);
    string s(buf);
    vector<ll> ones;
    for (size_t i = 0; i < s.size(); ++i)
        if (s[i] == '1') ones.push_back(i);
    if (ones.size() % 2) { printf("-1\n"); return 0; }
    ll moves = 0;
    for (size_t i = 0; i < ones.size(); i += 2) moves += ones[i + 1] - ones[i];        // pair the ones off from the left
    printf("%lld\n", moves);
}
