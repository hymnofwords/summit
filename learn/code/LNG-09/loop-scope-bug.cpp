// demo: loop counter i does not exist outside its for statement (diagnostic)
#include <iostream>
using namespace std;

int main() {
    for (int i = 0; i < 3; i++) {
        cout << i << ' ';
    }
    cout << i << '\n';  // error: 'i' was not declared in this scope
}
