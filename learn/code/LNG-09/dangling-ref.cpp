// demo: returning a reference to a local variable is dangling UB (diagnostic)
#include <iostream>
using namespace std;

int& badRef(int x) {
    int tmp = x + 1;
    return tmp;  // tmp dies the instant badRef returns!
}

int main() {
    cout << badRef(5) << '\n';
}
