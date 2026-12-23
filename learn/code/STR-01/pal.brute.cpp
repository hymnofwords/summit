#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    int n = s.size(), half = (n + 1) / 2;
    int bestDist = INT_MAX;
    string best;
    int total = 1;
    for (int i = 0; i < half; ++i) total *= 4;     // palindromes over the letters a..d
    for (int code = 0; code < total; ++code) {
        string t(n, 'a');
        int c = code;
        for (int i = 0; i < half; ++i) { t[i] = t[n - 1 - i] = 'a' + c % 4; c /= 4; }
        int dist = 0;
        for (int i = 0; i < n; ++i) dist += t[i] != s[i];
        if (dist < bestDist || (dist == bestDist && t < best)) { bestDist = dist; best = t; }
    }
    printf("%d\n%s\n", bestDist, best.c_str());
}
