#include <vector>
#include <algorithm>
#include <iostream>
int main(){
 int nl,nr,m;std::cin>>nl>>nr>>m;std::vector<unsigned>g(nl);for(int u,v;m--;){std::cin>>u>>v;g[u]|=1U<<v;}
 int d=0;
 for(unsigned s=0;s<(1U<<nl);++s){unsigned nb=0;for(int u=0;u<nl;++u)if(s>>u&1)nb|=g[u];d=std::max(d,__builtin_popcount(s)-__builtin_popcount(nb));}
 std::vector<int>dp(1U<<nr,-1);dp[0]=0;
 for(int u=0;u<nl;++u){auto old=dp;for(unsigned mask=0;mask<old.size();++mask)if(old[mask]>=0)for(int v=0;v<nr;++v)if((g[u]>>v&1)&&!(mask>>v&1))dp[mask|(1U<<v)]=std::max(dp[mask|(1U<<v)],old[mask]+1);}
 std::cout<<*std::max_element(dp.begin(),dp.end())<<' '<<d<<'\n';
}
