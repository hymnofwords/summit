#include <iostream>
#include <sstream>
#include "selection.hpp"
int main() {
    int n,k; std::cin>>n>>k;
    std::vector<Value> values(n);
    std::ostringstream buffer;
    for(auto& x:values) {std::cin>>x; buffer<<x<<' ';}
    auto q=values, lib=values, det=values;
    std::mt19937_64 rng(43);
    std::istringstream input(buffer.str());
    std::cout<<quickselect(q,k-1,rng)<<' '<<library_select(lib,k-1)<<' '
             <<deterministic(det,0,n,k-1)<<' '<<stream_select(input,n,k)<<'\n';
}
