// demo: non-const reference cannot bind to literal 4 (compile error diagnostic)
#include <iostream>
using namespace std;

void reset(int& x) {
    x = 0;
}

int main() {
    reset(4);
}
