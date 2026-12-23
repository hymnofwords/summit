// Number of bounded fields, the largest doubled area, and the fences with one field on both sides.
#include "faces.hpp"

int main() {
    Drawing d = read_drawing();
    Faces faces(d);
    int fields = 0, lonely = 0;
    long long largest = 0;
    for (long long area : faces.twice_area)
        if (area > 0) ++fields, largest = std::max(largest, area);
    for (int e = 0; e < int(d.edges.size()); ++e)
        if (faces.face_of[2 * e] == faces.face_of[2 * e + 1]) ++lonely;
    std::cout << fields << ' ' << largest << ' ' << lonely << '\n';
}
