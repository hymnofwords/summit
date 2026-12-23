// Sorting a bit string with neighbour swaps, teaching version.
// Input: a string of 0s and 1s. One move swaps two neighbouring characters. Output: the fewest moves after which all
// the 0s stand before all the 1s.
#include <iostream>
#include <string>
using namespace std;
// [region solve]
long long fewestSwaps(const string& s) {
    // A move that swaps "10" into "01" removes exactly one pair (a 1 somewhere before a 0), and no move can remove more.
    // So the answer is the number of such pairs. Walk left to right counting the 1s seen so far.
    long long onesSoFar = 0, pairs = 0;
    for (char c : s) {
        if (c == '1') ++onesSoFar;
        else pairs += onesSoFar;                             // this 0 has every earlier 1 in front of it
    }
    return pairs;
}
// [endregion]

int main() {
    string s;
    cin >> s;
    cout << fewestSwaps(s) << "\n";
}
