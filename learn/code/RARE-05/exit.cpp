// For each bounded face: twice its area, and how many fences you climb to get outside.
#include "faces.hpp"

int main() {
    Drawing d = read_drawing();
    Faces faces(d);
    int count = int(faces.walk.size());
    // [region dual]
    std::vector<int> climbs(count, -1), queue;
    for (int f = 0; f < count; ++f)
        if (faces.twice_area[f] <= 0) climbs[f] = 0, queue.push_back(f);  // start outside
    for (int i = 0; i < int(queue.size()); ++i) {
        int f = queue[i];
        for (int h : faces.walk[f]) {
            int g = faces.face_of[h ^ 1];  // the face on the other side of this fence
            if (climbs[g] < 0) climbs[g] = climbs[f] + 1, queue.push_back(g);
        }
    }
    // [endregion]
    std::vector<std::pair<long long, int>> answer;
    for (int f = 0; f < count; ++f)
        if (faces.twice_area[f] > 0) answer.push_back({faces.twice_area[f], climbs[f]});
    std::sort(answer.begin(), answer.end());
    std::cout << answer.size() << '\n';
    for (auto [area, steps] : answer) std::cout << area << ' ' << steps << '\n';
}
