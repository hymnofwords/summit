#include <algorithm>
#include <numeric>
#include <iostream>
#include <vector>
int main(){
 int n;std::cin>>n;std::vector<std::vector<int>>a(n,std::vector<int>(n)),b=a;
 for(int u=0;u<n;++u)for(int j=0,x;j<n;++j){std::cin>>x;a[u][x]=j;}
 for(int u=0;u<n;++u)for(int j=0,x;j<n;++j){std::cin>>x;b[u][x]=j;}
 std::vector<int>p(n),lo(n,-1),hi(n,-1);std::iota(p.begin(),p.end(),0);
 int count=0;
 do{
  std::vector<int>inv(n);for(int u=0;u<n;++u)inv[p[u]]=u;
  bool ok=true;for(int u=0;u<n;++u)for(int v=0;v<n;++v)if(a[u][v]<a[u][p[u]]&&b[v][u]<b[v][inv[v]])ok=false;
  if(ok){++count;for(int u=0;u<n;++u){if(lo[u]<0||a[u][p[u]]<a[u][lo[u]])lo[u]=p[u];if(hi[u]<0||a[u][p[u]]>a[u][hi[u]])hi[u]=p[u];}}
 }while(std::next_permutation(p.begin(),p.end()));
 for(int x:lo)std::cout<<x<<' ';
 for(int x:hi)std::cout<<x<<' ';
 std::cout<<(count==1)<<'\n';
}
