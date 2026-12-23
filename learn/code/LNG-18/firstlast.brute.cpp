#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<string> nm(n);
    vector<int> sc(n);
    for (int i = 0; i < n; ++i) {
        char buf[64];
        scanf("%63s %d", buf, &sc[i]);
        nm[i] = buf;
    }
    vector<string> names = nm;
    sort(names.begin(), names.end());
    names.erase(unique(names.begin(), names.end()), names.end());
    for (auto& s : names) {
        int f = 0, l = 0;
        bool seen = false;
        for (int i = 0; i < n; ++i)
            if (nm[i] == s) { if (!seen) f = sc[i]; l = sc[i]; seen = true; }
        printf("%s %d %d\n", s.c_str(), f, l);
    }
}
