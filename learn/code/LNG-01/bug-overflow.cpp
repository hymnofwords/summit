#include <iostream>

int main() {
    int width, height;
    std::cin >> width >> height;
    int area = width * height;                   // bug: 50000 * 50000 does not fit in int
    std::cout << area << "\n";
}
