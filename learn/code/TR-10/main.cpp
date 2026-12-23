#include <iostream>
#include "patterns.hpp"
int main(){
    int n,k,q;std::cin>>n>>k>>q;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    std::vector<I64>colour(n);for(auto&x:colour)std::cin>>x;
    std::vector<int>mark(k);for(int&x:mark)std::cin>>x;
    HLD t(g);CentroidTree c(g);ActivePairs a(c);
    std::cout<<same_colour_distance(t,colour)<<' '<<cover_walk(t,mark)<<'\n';
    while(q--){int u;std::cin>>u;a.toggle(u);std::cout<<a.answer()<<'\n';}
}