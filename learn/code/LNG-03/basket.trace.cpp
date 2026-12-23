// LNG-03.06 Trace: reading numbers through a small input buffer, counting the trips to the input.
#include <bits/stdc++.h>
using namespace std;

struct Basket : streambuf {
    string shop; size_t next = 0, room; int trips = 0; vector<char> basket;
    Basket(string text, size_t r) : shop(move(text)), room(r), basket(r) {}
    int underflow() override {
        if (next >= shop.size()) return EOF;
        size_t k = min(room, shop.size() - next);
        copy_n(shop.begin() + long(next), k, basket.begin());
        next += k; trips++;
        setg(basket.data(), basket.data(), basket.data() + k);
        return (unsigned char)basket[0];
    }
};

int main() {
    const string text = "5 120 7 3300 48 9\n";
    Basket one(text, 1), eight(text, 8);
    istream a(&one), b(&eight);
    cout << "| Number read | Trips, one by one | Trips, basket of 8 | Left in the basket |\n|---:|---:|---:|---|\n";
    int x, y;
    while (a >> x && b >> y) {
        string wait;
        streamsize k = eight.in_avail();
        for (size_t i = eight.next - size_t(max<streamsize>(k, 0)); i < eight.next; i++) wait += text[i] == ' ' ? "·" : text[i] == '\n' ? "⏎" : string(1, text[i]);
        cout << "| " << x << " | " << one.trips << " | " << eight.trips << " | " << (wait.empty() ? "nothing" : "`" + wait + "`") << " |\n";
    }
    cout << "\nThe input has " << text.size() << " characters.\n";
}
