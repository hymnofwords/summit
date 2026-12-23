#include <iostream>
#include "snippets.hpp"
int main(){
 int n,m;std::cin>>n>>m;DSU dsu(n);Fenwick bit(n);SegmentSum seg(n);std::vector<I64>a(n);std::vector<std::vector<Edge>>g(n);
 for(int i=0;i<n;++i){std::cin>>a[i];bit.add(i,a[i]);seg.set(i,a[i]);}
 for(int i=0;i<m;++i){int u,v;I64 w;std::cin>>u>>v>>w;dsu.join(u,v);g[u].push_back({v,w});g[v].push_back({u,w});}
 auto d=distances(g,0);
 Choose c(n);
 for(int i=0;i<n;++i)std::cout<<(dsu.find(i)==dsu.find(0))<<' '<<bit.range(i,n)<<' '<<seg.range(i,n)<<' '<<(d[i]==INF?-1:d[i])<<' '<<power(a[i],i)<<' '<<c.get(n,i)<<'\n';
}