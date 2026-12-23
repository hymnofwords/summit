#include "hall.hpp"
#include <iostream>
int main(){int l,r,m;std::cin>>l>>r>>m;Graph g(l);for(int u,v;m--;){std::cin>>u>>v;g[u].push_back(v);}std::cout<<l-maximum_matching(g,r).size<<'\n';}
