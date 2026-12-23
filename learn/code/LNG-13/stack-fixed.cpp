#include <iostream>
#include <vector>
using namespace std;

int fixedSize[3'000'000];                // static storage, not on the stack

int main() {
    int n;
    cin >> n;
    vector<int> a(3'000'000);            // elements on the heap
    for (int i = 0; i < 3'000'000; ++i) a[i] = fixedSize[i] = i % n;
    cout << a[2'999'999] << " " << fixedSize[2'999'999] << "\n";
}
