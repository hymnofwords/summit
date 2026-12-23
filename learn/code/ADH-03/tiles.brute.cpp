#include <bits/stdc++.h>
using namespace std;
int main() {
    static char buf[300000];
    int n, k;
    scanf("%d %d %s", &n, &k, buf);
    string p = (string(buf) == "-") ? "" : string(buf);
    int m = p.size();
    auto valid = [&](const string& s) {
        for (int i = 0; i < n; ++i) {
            if (s[i] < 'a' || s[i] >= 'a' + k) return false;
            if (i >= 1 && s[i] == s[i - 1]) return false;
            if (i >= 2 && s[i] == s[i - 2]) return false;
        }
        return true;
    };
    int rest = n - m;
    long long total = 1;
    for (int i = 0; i < rest; ++i) total *= k;
    for (long long code = 0; code < total; ++code) {            // every completion, in dictionary order
        string tail(rest, 'a');
        long long x = code;
        for (int i = rest - 1; i >= 0; --i) { tail[i] = 'a' + x % k; x /= k; }
        string s = p + tail;
        if (valid(s)) { printf("%s\n", s.c_str()); return 0; }
    }
    printf("-1\n");
}
