#include <iostream>
#include "advanced.hpp"
int main(){
    int n;std::cin>>n;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    Diameter d(g);std::cout<<d.length<<'\n'<<d.centre.size();
    for(int u:d.centre)std::cout<<' '<<u;
    std::cout<<'\n';
    for(int u=0;u<n;++u)std::cout<<(u?" ":"")<<d.ecc[u];
    std::cout<<'\n';
}