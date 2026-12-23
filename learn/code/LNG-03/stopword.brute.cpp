#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<string> w; string s;
    while (cin >> s) w.push_back(s);
    size_t stop = size_t(find(w.begin(), w.end(), "end") - w.begin());
    long long sum = 0;
    for (size_t i = stop; i-- > 0;) {
        long long v = 0; bool neg = w[i][0] == '-';
        for (char c : w[i]) if (c != '-') v = v * 10 + (c - '0');
        sum += neg ? -v : v;
    }
    cout << w[stop + 1] << " " << sum << "\n";
}
