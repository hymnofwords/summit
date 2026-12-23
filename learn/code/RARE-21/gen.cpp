#include <random>
#include <iostream>
#include <vector>
#include <utility>
int main(int argc,char**argv){std::mt19937 r(argc>1?std::stoul(argv[1]):1);int nl=r()%9,nr=r()%9;std::vector<std::pair<int,int>>e;for(int u=0;u<nl;++u)for(int v=0;v<nr;++v)if(r()%3==0)e.push_back({u,v});if(!e.empty()&&r()%2)e.push_back(e.front());std::cout<<nl<<' '<<nr<<' '<<e.size()<<'\n';for(auto [u,v]:e)std::cout<<u<<' '<<v<<'\n';}
