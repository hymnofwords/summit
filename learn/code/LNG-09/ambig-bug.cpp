// demo: ambiguous overload call (compile error diagnostic)
#include <iostream>
using namespace std;

void show(int a, double b) { cout << a << ' ' << b << '\n'; }
void show(double a, int b) { cout << a << ' ' << b << '\n'; }

int main() {
    show(0, 0);  // neither (int, double) nor (double, int) is strictly better!
}
