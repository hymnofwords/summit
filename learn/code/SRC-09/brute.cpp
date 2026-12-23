#include <iostream>
#include <vector>
int main(){int n;long long t;std::cin>>n>>t;std::vector<long long>a(n);for(auto&x:a)std::cin>>x;
 unsigned long long eq=0,between=0,four=0;
 for(int mask=0;mask<(1<<n);++mask){long long s=0;for(int i=0;i<n;++i)if(mask&(1<<i))s+=a[i];eq+=s==t;between+=t-2<=s&&s<=t+2;}
 for(auto x:a)for(auto y:a)for(auto z:a)for(auto w:a)four+=x+y+z+w==t;
 std::cout<<(eq>0)<<' '<<eq<<' '<<between<<'\n'<<four<<'\n';
}