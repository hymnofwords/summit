#include <string>
#include "faces.hpp"

int main() {
    Drawing d = read_drawing();
    Faces faces(d);
    std::cout << "| face | vertices met along the walk | steps | twice the signed area | what it is |\n|---:|---|---:|---:|---|\n";
    for (int f = 0; f < int(faces.walk.size()); ++f) {
        std::string route;
        for (int h : faces.walk[f]) {
            int tail = h % 2 == 0 ? d.edges[h / 2].first : d.edges[h / 2].second;
            route += std::to_string(tail + 1) + " ";
        }
        route.pop_back();
        std::cout << "| " << f + 1 << " | " << route << " | " << faces.walk[f].size() << " | " << faces.twice_area[f]
                  << " | " << (faces.twice_area[f] > 0 ? "bounded field" : "outside") << " |\n";
    }
}
