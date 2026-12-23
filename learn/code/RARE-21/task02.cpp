#include "hall.hpp"
#include <iostream>
int main(){int l,r,m;std::cin>>l>>r>>m;Graph g(l);for(int u,v;m--;){std::cin>>u>>v;g[u].push_back(v);}auto a=maximum_matching(g,r);if(a.size==l){std::cout<<"YES\n";return 0;}auto w=hall_witness(g,a);std::cout<<"NO\n"<<w.left.size();for(int u:w.left)std::cout<<' '<<u;std::cout<<'\n';}
