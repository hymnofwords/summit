struct Point { int x, y; };

bool test(Point a, Point b) {
    return a < b;
}

int main() {
    return test({1, 2}, {1, 3});
}
