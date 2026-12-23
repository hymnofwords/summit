#include <iostream>
#include "fisk.hpp"

int main() {
    Polygon P = read_polygon();
    int n = (int)P.size();
    std::vector<Ear> cut = triangulate(P);
    std::vector<int> colour = paint(n, cut);
    const char* name[] = {"red", "blue", "green"};
    int last = (int)cut.size() - 1;
    std::cout << "| Cut | Corner removed | Triangle | Painted when glued back | Colour |\n|---|---|---|---|---|\n";
    for (int i = 0; i <= last; ++i) {
        Ear e = cut[i];
        std::cout << "| " << i + 1 << " | " << (i == last ? "(last three)" : std::to_string(e.tip)) << " | " << e.prev << ", "
                  << e.tip << ", " << e.next << " | ";
        if (i == last) std::cout << "first: all three | " << e.prev << " " << name[colour[e.prev]] << ", " << e.tip << " "
                                 << name[colour[e.tip]] << ", " << e.next << " " << name[colour[e.next]] << " |\n";
        else std::cout << "number " << last - i + 1 << " | " << e.tip << " " << name[colour[e.tip]] << " |\n";
    }
}
