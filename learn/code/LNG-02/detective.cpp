// LNG-02 assignment, task 10: a program with three macro bugs. It was meant to print 8, 7, 600021.
// [region detective]
#include <bits/stdc++.h>
using namespace std;
#define CUBE(x) x * x * x
#define MINUS(a, b) a - b
#define LIMIT 2e5 + 7
int main() {
    cout << CUBE(1 + 1) << "\n";
    cout << 10 - MINUS(4, 1) << "\n";
    cout << 3 * LIMIT << "\n";
}
// [endregion]
