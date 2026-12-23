// LNG-05.01 Example 1: number of pages from a to b, and the sum of the page numbers.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region chapter]
    long long first, last;
    cin >> first >> last;
    long long pages = last - first + 1;
    long long sum = (first + last) * pages / 2;
    cout << pages << " " << sum << "\n";
    // [endregion]
}
