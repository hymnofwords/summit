#include <iostream>
using namespace std;

int main() {
    int a[5] = {4, 7, 1, 9, 3};
    const int* first = a + 1;
    const int* last = a + 4;
    long long total = 0;
    cout << "| step | p points to | *p | total | last - p |\n|---:|---|---:|---:|---:|\n";
    int step = 0;
    for (const int* p = first; p != last; ++p) {
        total += *p;
        cout << "| " << ++step << " | a[" << p - a << "] | " << *p << " | " << total << " | " << last - p << " |\n";
    }
    cout << "| end | a[4], the stop mark | not read | " << total << " | 0 |\n";
}
