// Ribbon pieces, teaching version.
// Input: n M, then n ribbon lengths (real numbers). Cut M pieces of the same length from the ribbons,
// at most floor(length / L) from a ribbon of that length, leftovers thrown away.
// Output: the longest possible common length L, to 6 decimals is enough.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

// [region solve]
// How many pieces of length L can the ribbons give? (A double: the count can be huge, only its size matters.)
double piecesAt(const std::vector<double>& rib, double L) {
    double pieces = 0;
    for (double r : rib) pieces += std::floor(r / L);
    return pieces;
}

// Largest L that still gives M pieces. The count of pieces only goes down as L goes up.
double longestPiece(const std::vector<double>& rib, double M) {
    double lo = 0;                                                    // a length that is surely fine (imaginary: tiny pieces)
    double hi = *std::max_element(rib.begin(), rib.end()) + 1;        // a length that is surely too long: no piece fits
    for (int round = 0; round < 100; ++round) {                       // a fixed number of rounds: no epsilon test
        double mid = (lo + hi) / 2;
        if (piecesAt(rib, mid) >= M) lo = mid;                        // mid still gives enough pieces: the answer is mid or longer
        else hi = mid;                                                // too few pieces: the answer is shorter
    }
    return lo;
}
// [endregion]

int main() {
    int n;
    double M;
    std::scanf("%d %lf", &n, &M);
    std::vector<double> rib(n);
    for (auto& r : rib) std::scanf("%lf", &r);
    std::printf("%.9f\n", longestPiece(rib, M));
}
