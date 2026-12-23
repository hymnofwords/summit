#include <iostream>
using namespace std;

int main() {
    int x = 10, y = 20;
    int* p = &x;
    int& r = x;
    p = &y;                              // the pointer now points to y, x is untouched
    cout << "after p = &y: x = " << x << ", *p = " << *p << "\n";
    r = y;                               // the reference still means x, so x changes
    cout << "after r = y:  x = " << x << ", &r == &x is " << (&r == &x) << "\n";
}
