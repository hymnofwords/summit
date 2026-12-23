#include <iostream>
#include "centroid.hpp"
int main(){
    int n,k,lo,hi,q;std::cin>>n>>k>>lo>>hi>>q;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[v].push_back(p);g[p].push_back(v);}
    CentroidTree t(g);Marks m(t);InsertMarks ins(t);
    for(int p:t.parent)std::cout<<p<<' ';
    std::cout<<'\n'<<exact_paths(t,k)<<' '<<range_paths(t,lo,hi)<<'\n';
    while(q--){int z,u;std::cin>>z>>u;if(z==1){m.toggle(u);ins.mark(u);}else std::cout<<m.nearest(u)<<' '<<ins.nearest(u)<<'\n';}
}