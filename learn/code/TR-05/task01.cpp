#include <iostream>
#include "tree_dp.hpp"
int main(){
    int n;std::cin>>n;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    Rooted t(g);
    Directions d(g,t);
    for(int u=0;u<n;++u)std::cout<<d.eccentricity(u)<<' '<<best_through(d,u)<<'\n';
}