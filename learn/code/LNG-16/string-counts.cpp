#include <iostream>
#include <string>
using namespace std;

long long calls = 0, found = 0;

void build(int len, int k, string& cur, bool prune) {
    ++calls;
    if ((int)cur.size() == len) { ++found; return; }
    for (int c = 0; c < k; ++c) {
        char ch = (char)('a' + c);
        if (prune && !cur.empty() && cur.back() == ch) continue;
        cur.push_back(ch);
        build(len, k, cur, prune);
        cur.pop_back();
    }
}

int main() {
    cout << "| length n | all strings (k = 3) | calls to build them | no equal neighbours | calls with the check |\n|---:|---:|---:|---:|---:|\n";
    for (int n = 1; n <= 8; ++n) {
        string cur;
        calls = found = 0;
        build(n, 3, cur, false);
        long long all = found, allCalls = calls;
        calls = found = 0;
        build(n, 3, cur, true);
        cout << "| " << n << " | " << all << " | " << allCalls << " | " << found << " | " << calls << " |\n";
    }
}
