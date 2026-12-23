#include <iostream>
#include <string>
using namespace std;

int step = 0;

void go(int len, int k, string& cur) {
    cout << "| " << ++step << " | " << (cur.empty() ? "(empty)" : cur) << " | ";
    if ((int)cur.size() == len) { cout << "complete: print it |\n"; return; }
    cout << "extend |\n";
    for (int c = 0; c < k; ++c) {
        char ch = (char)('a' + c);
        if (!cur.empty() && cur.back() == ch) {
            cout << "| " << ++step << " | " << cur + ch << " | pruned: equal neighbours |\n";
            continue;
        }
        cur.push_back(ch);
        go(len, k, cur);
        cur.pop_back();
    }
}

int main() {
    string cur;
    cout << "| step | prefix | action |\n|---:|---|---|\n";
    go(3, 2, cur);
}
