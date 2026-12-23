#include <iostream>
#include "merging.hpp"
int main(){
    int n;I64 k;std::cin>>n>>k;std::vector<std::vector<int>>g(n);
    for(int u=1;u<n;++u){int p;std::cin>>p;g[p].push_back(u);g[u].push_back(p);}
    Tree t(g);
    std::cout<<count_paths(t,g,k)<<'\n';
}