#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int K, N, total;
string cur;
bool go() {
    if ((int)cur.size() == total) {
        set<string> seen;
        string t = cur + cur + cur;
        for (int i = 0; i < total; ++i) seen.insert(t.substr(i, N));
        return (int)seen.size() == total;
    }
    for (int c = 0; c < K; ++c) {
        cur += (char)('0' + c);
        bool fresh = true;
        if ((int)cur.size() > N) {
            string last = cur.substr(cur.size() - N);
            fresh = cur.find(last) == cur.size() - N;
        }
        if (fresh && go()) return true;
        cur.pop_back();
    }
    return false;
}
int main() {
    cin >> K >> N;
    total = 1;
    for (int i = 0; i < N; ++i) total *= K;
    go();
    cout << cur << "\n";
}
