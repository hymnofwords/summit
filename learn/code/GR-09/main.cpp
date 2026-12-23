#include <iostream>
#include <set>
#include "routes.hpp"
int main(){
    int n,m,dir,k,len;std::cin>>n>>m>>dir>>k>>len;
    std::vector<Edge>e(m);std::vector<std::tuple<int,int,I64>>weighted;
    for(auto&[u,v]:e){I64 w;std::cin>>u>>v>>w;weighted.push_back({u,v,w});}
    auto t=euler_trail(n,e,dir!=0);std::cout<<t.has_value()<<' '<<(!t||valid_trail(*t,e,dir!=0))<<'\n';
    auto h=hamilton(n,e,dir!=0);bool valid=true;
    if(h){std::set<int>s(h->begin(),h->end());valid=static_cast<int>(s.size())==n&&static_cast<int>(h->size())==n;
        for(int i=1;i<n;++i){int u=(*h)[i-1],v=(*h)[i];bool ok=false;for(auto [a,b]:e)ok|=(a==u&&b==v)||(!dir&&a==v&&b==u);valid&=ok;}}
    std::cout<<h.has_value()<<' '<<valid<<'\n';
    auto db=debruijn(k,len);int count=1;for(int i=0;i<len;++i)count*=k;std::set<std::string>windows;
    for(int i=0;i<count;++i)windows.insert(db.substr(i,len));
    std::cout<<(static_cast<int>(db.size())==count+len-1&&static_cast<int>(windows.size())==count)<<'\n';
    auto cost=postman(n,weighted);std::cout<<(cost?*cost:-1)<<'\n';
}