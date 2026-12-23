// Plate piles, teaching version: cards come one at a time. A card may go on a pile whose top card is strictly larger, or start a pile.
// Input: n, then n card values. Output: the fewest piles needed.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
// The fewest piles equals the length of the longest non-decreasing subsequence. tails[k] = the smallest possible last value of
// a non-decreasing subsequence with k + 1 cards among the cards seen so far. The list stays sorted, so a binary search finds the spot.
int fewestPiles(const vector<int>& card) {
    vector<int> tails;
    for (int x : card) {
        auto place = upper_bound(tails.begin(), tails.end(), x);   // first tail strictly larger than x
        if (place == tails.end()) tails.push_back(x);              // x extends the longest subsequence found so far
        else *place = x;                                           // x is a smaller ending for a subsequence of that length
    }
    return tails.size();
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<int> card(n);
    for (auto& x : card) cin >> x;
    cout << fewestPiles(card) << "\n";
}
