#include <iostream>
#include "centroid.hpp"
int main(){
    int n,q;std::cin>>n>>q;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    CentroidTree t(g);
    Marks m(t);
    while(q--){int z,u;std::cin>>z>>u;if(z==1)m.toggle(u);else std::cout<<m.nearest(u)<<'\n';}
}