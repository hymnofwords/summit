#include <bits/stdc++.h>
using namespace std;
volatile int a[1 << 24];                     // 64 MiB array declared outside every function: static memory
int main() {
    for (int i = 0; i < (1 << 24); ++i) a[i] = i;
    cout << "filled " << (1 << 24) << " ints, last = " << a[(1 << 24) - 1] << "\n";
}
