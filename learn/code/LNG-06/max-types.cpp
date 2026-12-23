// LNG-06.04 max needs two values of the same type. Does not compile.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int a = 5;
    long long b = 3000000000LL;
    cout << max(a, b) << "\n";
}
