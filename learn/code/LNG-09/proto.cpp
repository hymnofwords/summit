// [region proto]
#include <iostream>
using namespace std;

int doubleIt(int x);  // forward declaration (prototype)

int main() {
    int n;
    cin >> n;
    cout << doubleIt(n) << '\n';
}

int doubleIt(int x) {
    return x * 2;
}
// [endregion]
