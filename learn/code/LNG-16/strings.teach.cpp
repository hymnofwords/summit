#include <bits/stdc++.h>
using namespace std;

void build(int len, int k, string& cur) {
    if ((int)cur.size() == len) { cout << cur << "\n"; return; }
    for (int c = 0; c < k; ++c) {
        char ch = (char)('a' + c);
        if (!cur.empty() && cur.back() == ch) continue;
        cur.push_back(ch);
        build(len, k, cur);
        cur.pop_back();
    }
}

int main() {
    int n, k;
    cin >> n >> k;
    string cur;
    build(n, k, cur);
}
