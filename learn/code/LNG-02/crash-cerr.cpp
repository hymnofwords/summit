// LNG-02.02 The crash program with one debugging note sent to cerr before the crash.
// [region cerr]
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "answer for test 1: 42\n";
    cerr << "note: about to divide\n";      // cerr: written at once, and it flushes cout first
    cout << "answer for test 2: 17\n";
    vector<int> empty;
    volatile int zero = (int)empty.size();
    cout << 100 / zero << "\n";             // division by zero: the program crashes here
}
// [endregion]
