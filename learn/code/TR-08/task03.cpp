#include <iostream>
#include "centroid.hpp"
int main(){
    int n,l,r;std::cin>>n>>l>>r;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    CentroidTree t(g);
    std::cout<<range_paths(t,l,r)<<'\n';
}