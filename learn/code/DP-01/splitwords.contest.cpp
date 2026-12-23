// Ways to cut a text into words, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    static char buffer[200005];
    scanf("%s", buffer);
    string text = buffer;
    int m;
    scanf("%d", &m);
    vector<string> words(m);
    for (auto& w : words) { scanf("%s", buffer); w = buffer; }
    const long long MOD = 1000000007;
    // [region snippet]
    int n = (int)text.size();
    vector<long long> ways(n + 1, 0);
    ways[0] = 1;
    for (int i = 1; i <= n; ++i)
        for (const string& w : words) {
            int len = (int)w.size();
            if (len <= i && text.compare(i - len, len, w) == 0) ways[i] = (ways[i] + ways[i - len]) % MOD;
        }
    // [endregion]
    printf("%lld\n", ways[n]);
}
