#include <bits/stdc++.h>
using namespace std;
int main() {
    volatile int a[1 << 20];                 // 4 MiB array declared inside main: it lives on the stack
    for (int i = 0; i < (1 << 20); ++i) a[i] = i;
    cout << "filled " << (1 << 20) << " ints, last = " << a[(1 << 20) - 1] << "\n";
}
