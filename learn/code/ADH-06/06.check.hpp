// Paint the strokes and print how many were needed, if the wall comes out right.
int main() {
    int n;
    std::cin >> n;
    std::vector<int> h(n), made(n);
    for (int& x : h) std::cin >> x;
    auto out = strokes(h);
    for (auto [l, r] : out)
        for (int i = l; i <= r; ++i) ++made.at(i);
    if (made == h) std::cout << out.size() << '\n';
    else std::cout << "BROKEN\n";
}
