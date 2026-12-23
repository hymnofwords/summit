#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
int main(){int n,q;std::cin>>n>>q;std::vector<long long>a(n);for(auto&x:a)std::cin>>x;auto curr=a;long long inv=0;
 for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)inv+=a[i]>a[j];
 std::cout<<inv<<'\n';
 while(q--){int l,r,idx;long long d,k;std::cin>>l>>r>>idx>>d>>k;int pos=-1;long long count=0;
 if(k>0)for(int i=0;i<n;++i){count+=std::max(0LL,a[i]);if(count>=k){pos=i;break;}}
 std::cout<<std::accumulate(a.begin()+l,a.begin()+r,0LL)<<' '<<*std::min_element(a.begin()+l,a.begin()+r)<<' '<<std::accumulate(curr.begin()+l,curr.begin()+r,0LL)<<' '<<pos<<'\n';curr[idx]+=d;}}
