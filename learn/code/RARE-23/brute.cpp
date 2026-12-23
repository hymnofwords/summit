#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <algorithm>
int main(){
 int h,n,k,f;std::cin>>h>>n>>k>>f;std::vector<int>a(n);for(int &v:a)std::cin>>v;
 int states=1;for(int i=0;i<h;++i)states*=3;
 std::vector<int>d(states,-1);std::queue<int>q;q.push(0);d[0]=0;
 while(!q.empty()){int s=q.front();q.pop();if(s==states-1)break;
  int t=s;std::vector<int>top(3,h);for(int i=0;i<h;++i){top[t%3]=std::min(top[t%3],i);t/=3;}
  for(int u=0;u<3;++u)if(top[u]<h)for(int v=0;v<3;++v)if(top[u]<top[v]){
   int power=1;for(int i=0;i<top[u];++i)power*=3;int z=s+(v-u)*power;
   if(d[z]<0){d[z]=d[s]+1;q.push(z);}
  }
 }
 std::map<std::vector<int>,int>dist{{a,0}};std::queue<std::vector<int>>p;p.push(a);int pancake=0;
 while(!p.empty()){auto v=p.front();p.pop();int dep=dist[v];if(std::is_sorted(v.begin(),v.end())){pancake=dep;break;}
  for(int i=2;i<=n;++i){std::reverse(v.begin(),v.begin()+i);if(!dist.count(v)){dist[v]=dep+1;p.push(v);}std::reverse(v.begin(),v.begin()+i);}
 }
 std::vector<std::vector<int>>dp(k+1,std::vector<int>(f+1));for(int i=1;i<=f;++i)dp[1][i]=i;
 for(int e=2;e<=k;++e)for(int x=1;x<=f;++x){dp[e][x]=x;for(int j=1;j<=x;++j)dp[e][x]=std::min(dp[e][x],1+std::max(dp[e-1][j-1],dp[e][x-j]));}
 std::cout<<d.back()<<' '<<pancake<<' '<<dp[k][f]<<'\n';
}
