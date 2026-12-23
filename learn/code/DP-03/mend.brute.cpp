// Brute force: try longer and longer palindromes made of the word's own letters; accept the first that contains the word as a subsequence.
#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    int n = s.size();
    string letters = s;
    sort(letters.begin(), letters.end());
    letters.erase(unique(letters.begin(), letters.end()), letters.end());
    int k = letters.size();
    for (int extra = 0;; ++extra) {
        int L = n + extra, half = (L + 1) / 2;
        long long total = 1;
        for (int i = 0; i < half; ++i) total *= k;
        for (long long code = 0; code < total; ++code) {
            string p(L, ' ');
            long long c = code;
            for (int i = 0; i < half; ++i) { p[i] = p[L - 1 - i] = letters[c % k]; c /= k; }
            int j = 0;
            for (char ch : p) if (j < n && ch == s[j]) ++j;
            if (j == n) { cout << extra << "\n"; return 0; }
        }
    }
}
