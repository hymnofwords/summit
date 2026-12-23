#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
int main(){
 int n,m;cin>>n>>m;vector<vector<int>>g(n);for(int i=0,u,v;i<m;++i){cin>>u>>v;g[u].push_back(v);}
 vector<long long>w(n);for(auto &x:w)cin>>x;vector<int>next(n);for(auto &x:next)cin>>x;
 vector<vector<bool>>reach(n,vector<bool>(n));for(int u=0;u<n;++u){reach[u][u]=true;for(int v:g[u])reach[u][v]=true;}
 for(int k=0;k<n;++k)for(int u=0;u<n;++u)for(int v=0;v<n;++v)reach[u][v]=reach[u][v]||(reach[u][k]&&reach[k][v]);
 bool strong=true;for(int u=0;u<n;++u)for(int v=0;v<n;++v){bool b=reach[u][v]&&reach[v][u];cout<<b<<b<<' ';strong&=b;}cout<<strong<<' ';
 long long best=0;for(int s=0;s<n;++s){
 vector<vector<bool>>seen(1<<n,vector<bool>(n));queue<pair<int,int>>q;q.push({1<<s,s});seen[1<<s][s]=true;
 while(!q.empty()){auto [mask,u]=q.front();q.pop();long long value=0;for(int v=0;v<n;++v)if(mask>>v&1)value+=w[v];best=max(best,value);for(int v:g[u]){int nm=mask|1<<v;if(!seen[nm][v]){seen[nm][v]=true;q.push({nm,v});}}}
 }cout<<best<<' ';
 for(int u=0;u<n;++u){vector<int>d(n,-1);int v=u,k=0;while(d[v]<0){d[v]=k++;v=next[v];}int mu=d[v],len=k-mu;for(int z=0;z<3;++z)cout<<mu<<' '<<len<<' ';for(int x:d)cout<<x<<' ';}
 cout<<'\n';
}
