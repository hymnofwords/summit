#include <iostream>
#include <string>
using namespace std;

struct Parcel {
    int id = 0;
    int weight = 0;
    string city;
};

void print(const Parcel& p) {
    cout << "id " << p.id << ", weight " << p.weight << ", city '" << p.city << "'\n";
}

int main() {
    Parcel a;                                 // the defaults from the struct
    Parcel b{7, 250, "Leeds"};                // in the order of the members
    Parcel c{.id = 8, .city = "York"};        // by name, the rest keeps its default
    Parcel d = b;                             // a full copy
    d.weight = 999;
    print(a); print(b); print(c); print(d);
}
