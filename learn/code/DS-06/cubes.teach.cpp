// Cube stacks, teaching version: a weighted union-find where the weight is "how many cubes are below".
// Input: n q, then q operations. Every cube starts in a stack of its own.
//   M x y : lift the whole stack that holds x and put it on top of the stack that holds y (nothing if they are the same stack).
//   C x   : print how many cubes are below cube x in its stack.
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
// [region solve]
struct CubeStacks {
    std::vector<int> parent, size;                          // the root of a tree is the cube at the bottom of its stack
    std::vector<int> below;                                 // below[x] = cubes below x counted from parent[x]; from the root after find
    explicit CubeStacks(int n) : parent(n + 1), size(n + 1, 1), below(n + 1, 0) {
        std::iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        if (parent[x] == x) return x;
        int p = parent[x];
        int root = find(p);
        below[x] += below[p];
        parent[x] = root;
        return root;
    }
    void move(int x, int y) {                               // put the stack of x on the stack of y
        int rx = find(x), ry = find(y);
        if (rx == ry) return;
        parent[rx] = ry;                                    // the bottom cube of x's stack now rests on y's whole stack
        below[rx] = size[ry];
        size[ry] += size[rx];
    }
    int cubesBelow(int x) {
        find(x);
        return below[x];
    }
};
// [endregion]

int main() {
    int n, q;
    std::cin >> n >> q;
    CubeStacks stacks(n);
    while (q--) {
        std::string op;
        int x, y;
        std::cin >> op >> x;
        if (op == "M") {
            std::cin >> y;
            stacks.move(x, y);
        } else {
            std::cout << stacks.cubesBelow(x) << "\n";
        }
    }
}
