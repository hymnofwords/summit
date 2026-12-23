#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> v = {2000000000, 2000000000, 2000000000};          // three numbers that each fit in an int
    long long right = accumulate(v.begin(), v.end(), 0LL);          // the start value 0LL makes the sum a long long
    long long wrong = accumulate(v.begin(), v.end(), 0);            // the start value 0 makes the sum an int
    cout << "with 0LL: " << right << "\n";
    cout << "with 0:   " << wrong << "\n";
}
