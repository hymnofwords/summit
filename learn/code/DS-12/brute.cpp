#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>
int main(){int n,k;std::cin>>n>>k;std::vector<long long>a(n);for(auto&x:a)std::cin>>x;
 for(int i=0;i<n;++i){int j=i-1;while(j>=0&&a[j]>=a[i])--j;std::cout<<j<<' ';}std::cout<<'\n';
 for(int i=0;i<n;++i){int j=i+1;while(j<n&&a[j]<=a[i])++j;std::cout<<(j==n?-1:j)<<' ';}std::cout<<'\n';
 long long best=0;for(int l=0;l<n;++l){long long h=1LL<<60;for(int r=l;r<n;++r){h=std::min(h,std::max(0LL,a[r]));best=std::max(best,h*(r-l+1));}}std::cout<<best<<'\n';
 for(int i=0;i+k<=n;++i){std::cout<<*std::min_element(a.begin()+i,a.begin()+i+k)<<' ';}std::cout<<'\n';
 for(int i=0;i+k<=n;++i){std::cout<<*std::min_element(a.begin()+i,a.begin()+i+k)<<':'<<a[i]<<' ';}std::cout<<'\n';
 std::vector<long long>d(n);d[0]=a[0];for(int i=1;i<n;++i)d[i]=a[i]+*std::max_element(d.begin()+std::max(0,i-k),d.begin()+i);std::cout<<d.back()<<'\n';
 int area=0;for(int top=0;top<3;++top)for(int bottom=top;bottom<3;++bottom)for(int l=0;l<n;++l)for(int r=l;r<n;++r){bool ok=true;for(int i=top;i<=bottom;++i)for(int j=l;j<=r;++j)ok&=a[j]>=i;if(ok)area=std::max(area,(bottom-top+1)*(r-l+1));}std::cout<<area<<'\n';
}