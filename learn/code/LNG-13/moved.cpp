#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> a{10, 20, 30, 40};
    const int* before = a.data();
    int& first = a[0];
    first = 11;                          // fine: the vector has not moved
    cout << "size " << a.size() << ", capacity " << a.capacity() << "\n";
    a.push_back(50);
    cout << "size " << a.size() << ", capacity " << a.capacity() << "\n";
    cout << "elements moved: " << (a.data() != before ? "yes" : "no") << "\n";
    // first is now a dangling reference. Reading it would be undefined behaviour.
}
