// Calm stretch, teaching version.
// Input: n D, then n integers. Output: the length of the longest contiguous segment whose largest value
// minus smallest value is at most D.
#include <algorithm>
#include <deque>
#include <iostream>
#include <vector>

// [region solve]
// Removing elements from a segment can only shrink its range, so for every right end the left end moves right only.
// Two deques give the window's maximum and minimum in O(1): they keep indices whose values are in order.
int longestCalm(const std::vector<long long>& a, long long D) {
    std::deque<int> maxQ, minQ;                  // maxQ: values falling from front to back; minQ: values rising
    int best = 0, l = 0;
    for (int r = 0; r < (int)a.size(); ++r) {
        while (!maxQ.empty() && a[maxQ.back()] <= a[r]) maxQ.pop_back();   // smaller values behind a[r] can never be the max again
        maxQ.push_back(r);
        while (!minQ.empty() && a[minQ.back()] >= a[r]) minQ.pop_back();
        minQ.push_back(r);
        while (a[maxQ.front()] - a[minQ.front()] > D) {                    // too wide: move l on
            ++l;
            if (maxQ.front() < l) maxQ.pop_front();                        // forget indices that left the window
            if (minQ.front() < l) minQ.pop_front();
        }
        best = std::max(best, r - l + 1);
    }
    return best;
}
// [endregion]

int main() {
    int n;
    long long D;
    std::cin >> n >> D;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << longestCalm(a, D) << "\n";
}
