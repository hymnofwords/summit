// Prints the number of bounded faces, then twice each area in increasing order.
// The drawing must be connected.
#include "faces.hpp"

int main() {
    Drawing drawing = read_drawing();
    Faces faces(drawing);
    std::vector<long long> areas;
    for (long long area : faces.twice_area)
        if (area > 0) areas.push_back(area);  // the outside face comes out as zero or negative
    std::sort(areas.begin(), areas.end());
    std::cout << areas.size() << '\n';
    for (long long area : areas) std::cout << area << '\n';
}
