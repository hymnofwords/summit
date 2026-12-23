#include <iostream>
using namespace std;

int main() {
    int a[3'000'000];                    // 12 MB of local variables
    int n;
    cin >> n;
    for (int i = 0; i < 3'000'000; ++i) a[i] = i % n;
    cout << a[2'999'999] << "\n";
}
