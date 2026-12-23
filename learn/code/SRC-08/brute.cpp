#include <iostream>
#include <vector>
#include <cstdlib>
int main(){
 int l,r,c,n;std::cin>>l>>r>>c>>n;std::vector<long long>a(n);for(auto&x:a)std::cin>>x;
 long long best=l; for(int x=l;x<=r;++x)if(std::abs(x-c)<std::abs(best-c))best=x;
 long long cost=1LL<<60;for(int x=-30;x<=30;++x){long long s=0;for(auto v:a)s+=std::abs(v-x);if(s<cost)cost=s;}
 std::cout<<best<<' '<<best<<' '<<best<<' '<<best<<' '<<cost<<'\n';
}