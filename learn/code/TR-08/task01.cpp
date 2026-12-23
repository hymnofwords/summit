#include <iostream>
#include "centroid.hpp"
int main(){
    int n;std::cin>>n;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    CentroidTree t(g);
    for(int u=0;u<n;++u)std::cout<<(u?" ":"")<<t.parent[u];
    std::cout<<'\n';
}