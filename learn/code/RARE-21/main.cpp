#include "hall.hpp"
#include <iostream>
int main(){
 int nl,nr,m;std::cin>>nl>>nr>>m;Graph g(nl);for(int u,v;m--;){std::cin>>u>>v;g[u].push_back(v);}
 auto mat=maximum_matching(g,nr);auto w=hall_witness(g,mat);
 for(int u=0;u<nl;++u)if(mat.left[u]!=-1){
  int v=mat.left[u];if(mat.right[v]!=u||std::find(g[u].begin(),g[u].end(),v)==g[u].end())return 2;
 }
 if(mat.size<nl&&!valid_bottleneck(g,nr,w.left))return 3;
 std::cout<<mat.size<<' '<<w.left.size()-w.neighbours.size()<<'\n';
}
