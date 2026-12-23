#include <algorithm>
#include <vector>
#include <limits>
#include <iostream>
int main(){int n,m;std::cin>>n>>m;std::vector<std::vector<long long>>a(n,std::vector<long long>(m));for(auto &r:a)for(auto &x:r)std::cin>>x;if(n>m){std::cout<<"IMPOSSIBLE\n";return 0;}std::vector<int>p(m);for(int j=0;j<m;++j)p[j]=j;long long lo=std::numeric_limits<long long>::max(),hi=std::numeric_limits<long long>::min();do{long long s=0;for(int i=0;i<n;++i)s+=a[i][p[i]];lo=std::min(lo,s);hi=std::max(hi,s);}while(std::next_permutation(p.begin(),p.end()));std::cout<<lo<<' '<<hi<<'\n';}
