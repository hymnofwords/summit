#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    for (int code = 0; code < (1 << n); ++code) {            // strings in lexicographic order: the first bit is the highest
        string s;
        for (int i = n - 1; i >= 0; --i) s += char('0' + (code >> i & 1));
        if (count(s.begin(), s.end(), '1') != k) continue;
        if (s.find("11") != string::npos) continue;
        puts(s.c_str());
        return 0;
    }
    puts("-1");
}
