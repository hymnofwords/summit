#include <iostream>
#include "centroid.hpp"
int main(){
    int n,k;std::cin>>n>>k;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    CentroidTree t(g);
    std::cout<<exact_paths(t,k)<<'\n';
}