#include <bits/stdc++.h>
using namespace std;

long long chars = 0, calls = 0;
struct CountLess {                              // compares like < and counts the characters it looks at
    bool operator()(const string& a, const string& b) const {
        ++calls;
        size_t i = 0;
        while (i < a.size() && i < b.size() && a[i] == b[i]) ++i;
        chars += (long long)i + 1;
        return a < b;
    }
};

int main() {
    cout << "| strings | length | key comparisons | characters looked at | per comparison |\n|---:|---:|---:|---:|---:|\n";
    for (int len : {3, 10, 100, 1000}) {
        set<string, CountLess> s;
        chars = calls = 0;
        for (int i = 0; i < 1000; ++i) {
            string w(len, 'a');                 // long common prefix: only the last character differs
            int v = i;
            for (int p = len - 1; p >= 0 && v > 0; --p, v /= 26) w[p] = char('a' + v % 26);
            s.insert(w);
        }
        cout << "| 1000 | " << len << " | " << calls << " | " << chars << " | " << chars / calls << " |\n";
    }
}
