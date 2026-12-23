#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<string> w(n);
    for (auto& s : w) { char b[64]; scanf("%63s", b); s = b; }
    for (int len = 0; len <= 40; ++len)
        for (int i = 0; i < n; ++i)
            if ((int)w[i].size() == len) puts(w[i].c_str());
}
