#include <bits/stdc++.h>
using namespace std;

long long sumTo(int n) {
    return n + sumTo(n - 1);               // no base case: nothing ever stops the calls
}

int main() {
    cout << sumTo(5) << endl;
}
