#include <iostream>
#include "patterns.hpp"
int main(){
    int n,q;std::cin>>n>>q;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    CentroidTree t(g);ActivePairs a(t);
    while(q--){int u;std::cin>>u;a.toggle(u);std::cout<<a.answer()<<'\n';}
}