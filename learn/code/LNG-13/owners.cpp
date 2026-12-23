#include <iostream>
#include <memory>
#include <string>
using namespace std;

struct Locker {
    string name;
    explicit Locker(string s) : name(std::move(s)) { cout << "open " << name << "\n"; }
    ~Locker() { cout << "close " << name << "\n"; }
};

int main() {
    auto a = make_unique<Locker>("A");
    {
        auto b = make_unique<Locker>("B");
        cout << "inner block ends\n";
    }                                    // b goes away here, so locker B closes
    auto c = std::move(a);               // ownership moves, the locker does not
    cout << "a is " << (a ? "full" : "empty") << ", c holds " << c->name << "\n";
}                                        // c goes away here
