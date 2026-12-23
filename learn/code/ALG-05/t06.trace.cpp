#include "guess.hpp"
#include "show.hpp"
static void table(const char* title, Poly v) {
    std::printf("**%s**\n\n| Level | Differences |\n|---:|---|\n", title);
    for (int d = 0; !v.empty(); ++d) {
        std::printf("| %d | %s |\n", d, row(v).c_str());
        bool flat = true;
        for (int x : v) flat = flat && x == 0;
        if (flat) break;
        for (std::size_t i = 0; i + 1 < v.size(); ++i) v[i] = sub(v[i + 1], v[i]);
        v.pop_back();
    }
    std::printf("\n");
}
int main() {
    Poly squares;
    int total = 0;
    for (int i = 0; i <= 6; ++i) total += i * i, squares.push_back(total);
    table("Sum of the first n squares, n = 0..6", squares);
    table("Regions of a circle cut by all chords between 1..6 points in general position", {1, 2, 4, 8, 16, 31});
}
