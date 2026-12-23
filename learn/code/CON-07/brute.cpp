#include <iostream>
#include <vector>
#include <algorithm>
int main(){
 int n,m;std::cin>>n>>m;std::vector<long long>a(n);for(auto&x:a)std::cin>>x;
 const long long inf=1LL<<50,mod=1000000007;std::vector<std::vector<long long>>d(n,std::vector<long long>(n,inf));for(int i=0;i<n;++i)d[i][i]=0;
 for(int i=0;i<m;++i){int u,v;long long w;std::cin>>u>>v>>w;d[u][v]=d[v][u]=std::min(d[u][v],w);}
 for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
 std::vector<std::vector<long long>>c(n+1,std::vector<long long>(n+1));c[0][0]=1;for(int i=1;i<=n;++i){c[i][0]=1;for(int j=1;j<=i;++j)c[i][j]=(c[i-1][j-1]+c[i-1][j])%mod;}
 for(int i=0;i<n;++i){long long s=0,p=1,base=(a[i]%mod+mod)%mod;for(int j=i;j<n;++j)s+=a[j];for(int j=0;j<i;++j)p=p*base%mod;std::cout<<(d[0][i]<inf)<<' '<<s<<' '<<s<<' '<<(d[0][i]==inf?-1:d[0][i])<<' '<<p<<' '<<c[n][i]<<'\n';}
}