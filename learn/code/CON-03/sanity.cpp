// Five classic mistakes, one per mode. The mode is the first argument.
#include <bits/stdc++.h>
using namespace std;

__attribute__((noinline)) int readAt(const int* p, int i) { return p[i]; }

const char* what(int value) { return value == 1 ? "a real element" : "garbage from outside the array"; }

int main(int argc, char** argv) {
    int mode = argc > 1 ? atoi(argv[1]) : 0;
    int big = argc > 2 ? atoi(argv[2]) : 0;      // the run-time value that triggers the mistake
    if (mode == 1) {
        int x = 2147483647;
        x += big;                                // signed overflow when big > 0
        cout << "x = " << x << "\n";
    } else if (mode == 2) {
        int bits = 1 << big;                     // shift count must be below 32
        cout << "1 << " << big << " = " << bits << "\n";
    } else if (mode == 3) {
        vector<int> v(5, 1);
        cout << "v[" << big << "] is " << what(v[big]) << "\n";
    } else if (mode == 4) {
        int a[5] = {1, 1, 1, 1, 1};
        cout << "a[" << big << "] is " << what(a[big]) << "\n";
    } else if (mode == 5) {
        int len = 5;
        int* p = new int[len];
        fill(p, p + len, 1);
        cout << "p[" << big << "] is " << what(readAt(p, big)) << "\n";   // the size is lost inside readAt
        delete[] p;
    }
}
