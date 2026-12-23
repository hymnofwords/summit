// Lattice drawings small enough for trying every vertex set (at most 16 points).
#include "gridgen.hpp"
#include <sstream>

int main(int, char** argv) {
    unsigned seed = unsigned(std::stoul(argv[1]));
    for (;; seed += 1000003u) {
        std::ostringstream text;
        auto* old = std::cout.rdbuf(text.rdbuf());
        make_drawing(seed, seed % 2 == 0);
        std::cout.rdbuf(old);
        if (std::stoi(text.str()) <= 16) {
            std::cout << text.str();
            return 0;
        }
    }
}
