#include <iostream>
#include "patterns.hpp"
int main(){
    int n;std::cin>>n;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    std::vector<I64>colour(n);for(auto&x:colour)std::cin>>x;
    HLD t(g);std::cout<<same_colour_distance(t,colour)<<'\n';
}