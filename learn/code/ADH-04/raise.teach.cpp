// Raise all but one, teaching version.
// One operation picks one number and adds 1 to every OTHER number. Input: n, then n numbers. Output: the fewest
// operations after which all the numbers are equal.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
long long fewestOperations(const vector<long long>& a) {
    // Adding 1 to everyone but x changes the gaps between numbers in the same way as taking 1 away from x.
    // So the task is to bring every number down to the smallest one, one unit at a time.
    long long smallest = *min_element(a.begin(), a.end());
    long long total = 0;
    for (long long x : a) total += x - smallest;
    return total;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << fewestOperations(a) << "\n";
}
