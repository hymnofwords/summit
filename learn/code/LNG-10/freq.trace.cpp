// Prints the trace table for LNG-10.04: a tally of 12 dice rolls, box by box.
#include <iostream>
#include <string>
int main() {
    int rolls[12] = {3, 6, 2, 6, 6, 1, 4, 3, 6, 5, 2, 6};
    int cnt[7] = {};     // boxes 1..6 are used; box 0 stays empty so that cnt[face] needs no shifting
    std::cout << "| Roll | Face | cnt[1] | cnt[2] | cnt[3] | cnt[4] | cnt[5] | cnt[6] |\n";
    std::cout << "|---:|---:|---:|---:|---:|---:|---:|---:|\n";
    for (int r = 0; r < 12; r++) {
        cnt[rolls[r]]++;
        std::cout << "| " << r + 1 << " | " << rolls[r];
        for (int f = 1; f <= 6; f++) std::cout << " | " << (f == rolls[r] ? "**" + std::to_string(cnt[f]) + "**" : std::to_string(cnt[f]));
        std::cout << " |\n";
    }
}
