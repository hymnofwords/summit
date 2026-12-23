#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// FKM: all Lyndon words whose length divides n, in order; together they spell a de Bruijn sequence
struct Necklaces {
    int n, k;
    vector<int> a;
    vector<string> necklaces;
    string debruijn;
    Necklaces(int len, int letters) : n(len), k(letters), a(len + 1, 0) { go(1, 1); }
    void go(int t, int p) {                                     // p: length of the Lyndon prefix
        if (t > n) {
            if (n % p == 0) {
                string s;
                for (int i = 1; i <= n; ++i) s += char('0' + a[i]);
                necklaces.push_back(s);
                debruijn += s.substr(0, p);
            }
            return;
        }
        a[t] = a[t - p];                                        // keep repeating the prefix
        go(t + 1, p);
        for (int c = a[t - p] + 1; c < k; ++c) {                // or break it with a larger letter
            a[t] = c;
            go(t + 1, t);
        }
    }
};
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    Necklaces z(n, k);
    cout << z.necklaces.size() << "\n";
    for (auto& s : z.necklaces) cout << s << "\n";
    cout << z.debruijn << "\n";
}
