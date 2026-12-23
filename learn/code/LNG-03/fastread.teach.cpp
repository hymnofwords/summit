// LNG-03.06 The hand-written reader in a full program: the sum and the largest of n numbers.
#include <bits/stdc++.h>
using namespace std;

// [region reader]
// readInt(): reads the next whole number one character at a time.
// Needs: the input really contains a number next, and it fits in an int. No error checking.
int readInt() {
    int c = getchar();
    while (c == ' ' || c == '\n' || c == '\r') c = getchar();   // skip spaces and line ends
    bool negative = false;
    if (c == '-') {
        negative = true;
        c = getchar();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');      // put one more digit on the right
        c = getchar();
    }
    return negative ? -x : x;
}
// [endregion]

int main() {
    int n = readInt();
    long long sum = 0;
    int largest = INT_MIN;
    for (int i = 0; i < n; i++) {
        int x = readInt();
        sum += x;
        largest = max(largest, x);
    }
    printf("%lld %d\n", sum, largest);
}
