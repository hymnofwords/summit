// LNG-06.04 Without brackets, << takes n first and == comes after it. Does not compile.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n = 3;
    cout << n << " new message" << n == 1 ? "" : "s";
}
